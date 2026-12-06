#ifndef _EDITOR_UTILS_LSPCLIENT_H
#define _EDITOR_UTILS_LSPCLIENT_H

#include <atomic>
#include <cstddef>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "edui/codeEdit.hpp"
#include "edui/signal.hpp"
#include "edui/textEdit.hpp"
#include "nlohmann/json_fwd.hpp"
#include "subprocess.h"

namespace editor {
enum LspMessageType { LSP_NONE = 0, LSP_INITIALIZE, LSP_INITIALIZED, LSP_DIDOPEN };
enum LspDocumentSaveReason { LSPSAVEREASON_MANUAL = 1, LSPSAVEREASON_AFTERDELAY, LSPSAVEREASON_FOCUSOUT };

struct LspHover {};

class LspClient {
public:
	edui::Signal publishedDiagnostics;
	edui::SignalT2<std::string, edui::DiagnosticRange> hoverResponse;
	edui::SignalT<std::vector<edui::CodeCompletion>> completionResponse;

	std::vector<char> triggerChars = {};

	LspClient();
	~LspClient();
	void start();
	void unload();

	void changeWorkspaceFolder(const std::filesystem::path &dirPath);
	void didChangeConfiguration(const std::filesystem::path &dirPath);
	void didOpen(const std::filesystem::path &path, const std::string &text);
	void didClose(const std::filesystem::path &path);
	void didChange(const std::filesystem::path &path, int startLine, int startChar, int endLine, int endChar,
				   const std::string &newText);
	void willSave(const std::filesystem::path &path, LspDocumentSaveReason saveReason = LSPSAVEREASON_MANUAL);
	void didSave(const std::filesystem::path &path, const std::string &text);
	void requestHover(const std::filesystem::path &path, edui::CursorPosition pos);
	void requestCompletion(const std::filesystem::path &path, edui::CursorPosition pos);

	std::vector<edui::CodeDiagnostic> &getDiagnostics(const std::string &id);
	std::map<std::string, std::vector<edui::CodeDiagnostic>> &getDiagnosticsMap();

private:
	const int LSPCLIENT_BUFFER_SIZE = 4096;

	subprocess_s process;
	std::atomic<bool> alive = false;

	// A Signal to receive messages from the thread that reads stdout of LSP. The main thread connects while the reader
	// thread invokes.
	edui::SignalT<std::string> receive;
	LspMessageType lastMessageType;
	int nextRequestId = 2;
	std::string receiveBuffer = "";

	std::thread outThread;
	std::thread errThread;

	std::map<std::string, std::vector<edui::CodeDiagnostic>> diagnostics = {};
	std::map<std::string, int> fileVersions = {};

	void writeLuaConfig();

	void outLoop();
	void errLoop();

	void handleOut(char buf[], size_t size);
	void handleMessage(const nlohmann::json &msg);

	void handlePublishDiagnostics(const nlohmann::json &msg);
	void handleHoverResponse(const nlohmann::json &msg);
	void handleCompletionResponse(const nlohmann::json &msg);

	void writeString(const std::string &str);
	void writeJson(const nlohmann::json &json);

	void writeNotification(const std::string &method, const nlohmann::json &params);
	void writeRequest(const std::string &method, const nlohmann::json &params);

	void writeInitialize();
	void writeInitialized();
};
}  // namespace editor

#endif
