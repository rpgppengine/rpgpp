#include "utils/lspClient.hpp"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <exception>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "editor.hpp"
#include "edui/codeEdit.hpp"
#include "edui/textEdit.hpp"
#include "nlohmann/json_fwd.hpp"
#include "raylib.h"
#include "subprocess.h"

using namespace editor;

LspClient::LspClient() {
	writeLuaConfig();

	receive.connect([this](std::string msg) {
		try {
			auto res = nlohmann::json::parse(msg);
			handleMessage(res);
		} catch (...) {
			TraceLog(TraceLogLevel::LOG_WARNING, "[LSP] Error parsing JSON Message!\n");
		}
	});
}

LspClient::~LspClient() { unload(); }

void LspClient::start() {
	unload();

	std::filesystem::path currentDir = GetWorkingDirectory();
	std::filesystem::path lspWorkingDir = currentDir / "luals" / "bin";
	std::filesystem::path lspExecPath = lspWorkingDir / "lua-language-server";
	std::filesystem::path lspMainPath = currentDir / "luals" / "main.lua";
	std::filesystem::path luaConfigPath = currentDir / "resources" / "luaconfig" / ".luarc.json";

	std::string workingDirStr = currentDir.string();
	std::string execPathStr = lspExecPath.string();
	std::string configStr = luaConfigPath.string();

	std::string configArg = "--configpath=" + configStr;
	const char *cmd[] = {execPathStr.c_str(), configArg.c_str(), nullptr};

	// const char *cmd[] = {execPathStr.c_str(), nullptr};

	int result = subprocess_create(cmd, subprocess_option_search_user_path | subprocess_option_no_window, &process);

	this->alive.store(result == 0, std::memory_order_release);

	if (result != 0) {
		TraceLog(TraceLogLevel::LOG_ERROR, "[LSP] The Language Server could not be started!\n");

		Editor::getInstance().getInterface().showErrorMessage(
			TextFormat("The Language Server could not be started!\n%i", result));
	} else {
		TraceLog(TraceLogLevel::LOG_INFO, "[LSP] lua-language-server started successfully.\n");

		outThread = std::thread(&LspClient::outLoop, this);
		errThread = std::thread(&LspClient::errLoop, this);

		writeInitialize();
	}
}

void LspClient::unload() {
	if (alive.exchange(false, std::memory_order_acq_rel)) {
		int returnCode = 0;
		subprocess_join(&process, &returnCode);
		subprocess_destroy(&process);

		TraceLog(TraceLogLevel::LOG_INFO, "[LSP] Lua Language Server exited with %i", returnCode);
	}

	if (outThread.joinable()) {
		outThread.join();
	}

	if (errThread.joinable()) {
		errThread.join();
	}
}

void LspClient::writeLuaConfig() {
	std::filesystem::path currentDir = GetWorkingDirectory();
	std::filesystem::path luaConfigPath = currentDir / "resources" / "luaconfig" / ".luarc.json";
	std::filesystem::path workspaceLibrary = currentDir / "resources" / "luadef";

	nlohmann::json j = {{"$schema", "https://raw.githubusercontent.com/LuaLS/vscode-lua/master/setting/schema.json"},
						{"workspace.library", nlohmann::json::array({workspaceLibrary.string()})},
						{"workspace.checkThirdParty", false},
						{"hover.previewFields", 0},
						{"runtime.version", "Lua 5.4"}};

	SaveFileText(luaConfigPath.string().c_str(), j.dump().c_str());
}

std::vector<edui::CodeDiagnostic> &LspClient::getDiagnostics(const std::string &id) { return diagnostics[id]; }

std::map<std::string, std::vector<edui::CodeDiagnostic>> &LspClient::getDiagnosticsMap() { return diagnostics; }

void LspClient::changeWorkspaceFolder(const std::filesystem::path &dirPath) {
	if (!std::filesystem::is_directory(dirPath)) return;

	std::string uriStr = TextFormat("file://%s", dirPath.c_str());
	nlohmann::json params = {{"event",
							  {{"added", nlohmann::json::array({{{"uri", uriStr}, {"name", dirPath.filename()}}})},
							   {"removed", nlohmann::json::array()}}}};
	writeNotification("workspace/didChangeWorkspaceFolders", params);
}

void LspClient::didChangeConfiguration(const std::filesystem::path &dirPath) {
	nlohmann::json params = {
		{"settings",
		 {{"Lua",
		   {{"runtime", {{"version", "Lua 5.4"}}},
			{"workspace", {{"library", nlohmann::json::array({dirPath.string()})}, {"checkThirdParty", false}}},
			{"diagnostics", {{"globals", nlohmann::json::array()}}}}}}}};
	writeNotification("workspace/didChangeConfiguration", params);
}

void LspClient::didOpen(const std::filesystem::path &path, const std::string &text) {
	std::string uri = TextFormat("file://%s", path.c_str());
	writeNotification("textDocument/didOpen",
					  {{"textDocument", {{"uri", uri}, {"languageId", "lua"}, {"version", 1}, {"text", text}}}});
	fileVersions[uri] = 1;
}

void LspClient::didClose(const std::filesystem::path &path) {
	writeNotification("textDocument/didClose", {{"textDocument", {{"uri", TextFormat("file://%s", path.c_str())}}}});
}

void LspClient::didChange(const std::filesystem::path &path, int startLine, int startChar, int endLine, int endChar,
						  const std::string &newText) {
	std::string pathStr = path.string();
	std::string uri = TextFormat("file://%s", pathStr.c_str());

	if (fileVersions.count(uri) == 0) {
		TraceLog(TraceLogLevel::LOG_WARNING, "[LSP] %s does not have an entry in the fileVersions map.", path.c_str());
		return;
	}

	int newVersion = fileVersions[uri] + 1;
	fileVersions[uri] = newVersion;
	/*
	nlohmann::json props = {
		{"textDocument", {{"uri", uri}, {"version", newVersion}}},
		{"contentChanges", nlohmann::json::array({{"range",
												   {{"start", {{"line", startLine}, {"character", startChar}}},
													{"end", {{"line", endLine}, {"character", endChar}}}}},
												  {"text", newText}})}};
	writeJsonRpc("textDocument/didChange", props);
	*/
	nlohmann::json params = {{"textDocument", {{"uri", uri}, {"version", newVersion}}},
							 {"contentChanges", nlohmann::json::array({{{"text", newText}}})}};
	writeNotification("textDocument/didChange", params);
}

void LspClient::willSave(const std::filesystem::path &path, LspDocumentSaveReason saveReason) {
	std::string pathStr = path.string();
	std::string uri = TextFormat("file://%s", pathStr.c_str());
	nlohmann::json params = {{"textDocument", {{"uri", uri}}}, {"reason", static_cast<int>(saveReason)}};
	writeNotification("textDocument/willSave", params);
}

void LspClient::didSave(const std::filesystem::path &path, const std::string &text) {
	std::string pathStr = path.string();
	std::string uri = TextFormat("file://%s", pathStr.c_str());
	nlohmann::json params = {{"textDocument", {{"uri", uri}}, {"text", text}}};
	writeNotification("textDocument/didSave", params);
}

void LspClient::requestHover(const std::filesystem::path &path, edui::CursorPosition pos) {
	std::string pathStr = path.string();
	std::string uri = TextFormat("file://%s", pathStr.c_str());
	nlohmann::json params = {{"textDocument", {{"uri", uri}}},
							 {"position", {{"line", pos.row}, {"character", pos.column}}}};
	writeRequest("textDocument/hover", params);
}

void LspClient::requestCompletion(const std::filesystem::path &path, edui::CursorPosition pos) {
	std::string pathStr = path.string();
	std::string uri = TextFormat("file://%s", pathStr.c_str());
	nlohmann::json params = {{"textDocument", {{"uri", uri}}},
							 {"position", {{"line", pos.row}, {"character", pos.column}}}};
	writeRequest("textDocument/completion", params);
}

void LspClient::outLoop() {
	try {
		char buf[4096];
		while (alive.load(std::memory_order_acquire)) {
			int bytesRead = subprocess_read_stdout(&process, buf, sizeof(buf));
			if (bytesRead <= 0) {
				break;
			}

			handleOut(buf, bytesRead);
		}
	} catch (...) {
		TraceLog(TraceLogLevel::LOG_ERROR, "[LSP] Error in LSP stdout reading thread.\n");
	}
}

void LspClient::errLoop() {
	try {
		char buf[4096];
		while (alive.load(std::memory_order_acquire)) {
			int bytesRead = subprocess_read_stderr(&process, buf, sizeof(buf));
			if (bytesRead <= 0) {
				break;
			}

			printf("[LSP] (stderr)\n%s\n", buf);
			std::fflush(stdout);
		}
	} catch (...) {
		TraceLog(TraceLogLevel::LOG_ERROR, "[LSP] Error in LSP stderr reading thread.\n");
	}
}

void LspClient::handleOut(char *buf, size_t size) {
	if (buf == nullptr) return;
	if (size <= 0) return;

	receiveBuffer.append(buf, size);

	while (true) {
		const std::string sep = "\r\n\r\n";
		size_t headEnd = receiveBuffer.find(sep);
		if (headEnd == receiveBuffer.npos) {
			break;
		}

		const std::string contentLen = "Content-Length:";
		std::string head = receiveBuffer.substr(0, headEnd);
		size_t headFind = head.find(contentLen);
		if (headFind == head.npos) {
			receiveBuffer.erase(0, headEnd + sep.size());
			continue;
		}

		size_t valStart = headFind + contentLen.size();
		size_t valEnd = head.find("\r\n", valStart);
		std::string lenStr;
		if (valEnd == head.npos) {
			lenStr = head.substr(valStart);
		} else {
			lenStr = head.substr(valStart, valEnd - valStart);
		}

		size_t len;
		try {
			len = stoull(lenStr);
		} catch (...) {
			receiveBuffer.erase(0, headEnd + sep.size());
			continue;
		}

		size_t bodyStart = headEnd + sep.size();
		if (receiveBuffer.size() < bodyStart + len) {
			break;
		}

		std::string content = receiveBuffer.substr(bodyStart, len);
		receiveBuffer.erase(0, bodyStart + len);

		receive.invoke(content);
	}
}

void LspClient::handleMessage(const nlohmann::json &msg) {
	if (!msg.is_object()) return;

	printf("[LSP] %s\n", msg.dump().c_str());
	std::fflush(stdout);

	if (msg.contains("id")) {
		int id = msg["id"];
		if (id == 1 && !msg.contains("method")) {
			triggerChars.clear();

			auto &triggerCharsObj = msg["result"]["capabilities"]["completionProvider"]["triggerCharacters"];
			for (auto &triggerCharObj : triggerCharsObj) {
				std::string str = triggerCharObj;
				char c = str.front();
				this->triggerChars.push_back(c);
			}

			std::string serverName = msg["result"]["serverInfo"]["name"];
			TraceLog(TraceLogLevel::LOG_INFO, "[LSP] Initialized server %s", serverName.c_str());

			writeInitialized();

			std::filesystem::path libDefs = GetWorkingDirectory();
			libDefs /= "resources";
			libDefs /= "luadefs";
			didChangeConfiguration(libDefs);
		} else {
			if (msg.contains("result")) {
				auto &res = msg["result"];
				if (res.contains("contents")) {
					handleHoverResponse(msg);
				}
				if (res.contains("items")) {
					printf("got completion list: %s\n\n", res.dump().c_str());
					std::fflush(stdout);

					std::vector<edui::CodeCompletion> completions;
					auto &itemsObj = res["items"];
					for (auto &itemObj : itemsObj) {
						edui::CodeCompletion completion;
						completion.label = itemObj["label"];
						completion.textEdit.replacement = completion.label;

						if (itemObj.contains("textEdit")) {
							auto &textEditObj = itemObj["textEdit"];

							if (textEditObj.contains("range")) {
								auto &start = textEditObj["range"]["start"];
								auto &end = textEditObj["range"]["end"];

								completion.textEdit.beforeCursor.row = start["line"];
								completion.textEdit.beforeCursor.column = start["character"];

								completion.textEdit.afterCursor.row = end["line"];
								completion.textEdit.afterCursor.column = end["character"];
							}

							completion.textEdit.replacement = textEditObj["newText"];
						}

						if (itemObj.contains("insertText")) {
							completion.textEdit.replacement = itemObj["insertText"];
						}

						completions.push_back(completion);
					}

					completionResponse.invoke(completions);
				}
			}
		}
	} else {
		if (msg.contains("method")) {
			std::string method = msg["method"];
			nlohmann::json params = msg["params"];
			if (method == "textDocument/publishDiagnostics") {
				handlePublishDiagnostics(msg);
			}
		}
	}
}

void LspClient::handlePublishDiagnostics(const nlohmann::json &msg) {
	std::string method = msg["method"];
	nlohmann::json params = msg["params"];

	std::string uri = params["uri"];

	if (diagnostics.count(uri) == 0) {
		diagnostics[uri] = {};
	} else {
		diagnostics[uri].clear();
	}

	for (auto &obj : params["diagnostics"]) {
		auto rangeObj = obj["range"];

		edui::DiagnosticRange lspRange;
		auto startObj = rangeObj["start"];
		lspRange.start = {startObj["line"], startObj["character"]};
		auto endObj = rangeObj["end"];
		lspRange.end = {endObj["line"], endObj["character"]};

		std::string message = obj["message"];

		edui::CodeDiagnostic diagnostic;
		diagnostic.uri = uri;
		diagnostic.message = message;
		diagnostic.range = lspRange;

		if (obj.contains("severity")) {
			int severity = obj["severity"];
			diagnostic.severity = static_cast<edui::DiagnosticSeverity>(severity);
		}

		diagnostics[uri].push_back(diagnostic);
	}
}

void LspClient::handleHoverResponse(const nlohmann::json &msg) {
	auto &res = msg["result"];

	std::string content = res["contents"]["value"];

	edui::DiagnosticRange range;
	if (res.contains("range")) {
		auto rangeObj = res["range"];

		auto startObj = rangeObj["start"];
		range.start = {startObj["line"], startObj["character"]};
		auto endObj = rangeObj["end"];
		range.end = {endObj["line"], endObj["character"]};
	}

	hoverResponse.invoke(content, range);
}

void LspClient::writeString(const std::string &str) {
	std::FILE *stream = subprocess_stdin(&process);
	if (!stream) return;

	std::fprintf(stream, "Content-Length: %zu\r\n\r\n%s", str.size(), str.c_str());
	std::fflush(stream);
}

void LspClient::writeJson(const nlohmann::json &json) { writeString(json.dump()); }

void LspClient::writeNotification(const std::string &method, const nlohmann::json &params) {
	writeJson({{"jsonrpc", "2.0"}, {"method", method}, {"params", params}});
}

void LspClient::writeRequest(const std::string &method, const nlohmann::json &params) {
	int id = nextRequestId;
	nextRequestId++;
	writeJson({{"jsonrpc", "2.0"}, {"id", id}, {"method", method}, {"params", params}});
}

void LspClient::writeInitialize() {
	lastMessageType = LSP_INITIALIZE;
	writeJson({{"jsonrpc", "2.0"},
			   {"id", 1},
			   {"method", "initialize"},
			   {"params",
				{{"processId", nullptr},
				 {"workspaceFolders", nullptr},
				 {"capabilities",
				  {{{"synchronization", {{"willSave", true}, {"didSave", true}}}

				   },
				   {"workspace", {{"didChangeConfiguration", true}, {"workspaceFolders", true}}},
				   {"textDocument",
					{{"synchronization", {{"willSave", true}, {"didSave", true}}},
					 {"publishDiagnostics", {{"relatedInformation", true}}}}}}

				 }}}});
}

void LspClient::writeInitialized() {
	lastMessageType = LSP_INITIALIZED;
	writeNotification("initialized", nlohmann::json::object());
}
