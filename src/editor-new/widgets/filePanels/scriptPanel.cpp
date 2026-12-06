#include "widgets/filePanels/scriptPanel.hpp"

#include <cstddef>
#include <memory>
#include <string_view>
#include <vector>

#include "commands/textEditCommand.hpp"
#include "commands/textEditReplaceAllCommand.hpp"
#include "editor.hpp"
#include "edui/codeEdit.hpp"
#include "edui/gui.hpp"
#include "edui/label.hpp"
#include "edui/textEdit.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "services/interface.hpp"
#include "widgets/filePanels/filePanel.hpp"
#include "widgets/windows/textFindWindow.hpp"

using namespace editor;

ScriptPanel::ScriptPanel() {
	textEdit = std::make_shared<edui::CodeEdit>();
	textEdit->setSize({1, 0}, {1, -edui::EDUI_SECONDARY_HEIGHT});
	textEdit->showLineNumbers();
	add(textEdit);
	this->textEdit->setTriggerChars(Editor::getInstance().getResources().getLspClient().triggerChars);

	textEdit->onTextEdit.connect([this](edui::TextEditQuery a, edui::TextEditQuery b) {
		auto cmd = std::make_unique<TextEditCommand>();
		cmd->textEdit = this->textEdit.get();
		cmd->query = b;
		exec(std::move(cmd), false);

		Editor::getInstance().getResources().getLspClient().didChange(
			resource->fullFilePath, b.beforeCursor.row, b.beforeCursor.column, b.afterCursor.row, b.afterCursor.column,
			std::string(this->textEdit->getText()));

		const char &charAt = textEdit->getText().at(textEdit->getCharPos() - 1);
		printf("%i \n", charAt);
		auto cursorPos = textEdit->getCursorPos();

		if (requestEnable) {
			if (charAt >= 65 && charAt <= 90) {
				Editor::getInstance().getResources().getLspClient().requestCompletion(resource->fullFilePath,
																					  cursorPos);
				requestEnable = false;
			}
			if (charAt >= 97 && charAt <= 122) {
				Editor::getInstance().getResources().getLspClient().requestCompletion(resource->fullFilePath,
																					  cursorPos);
				requestEnable = false;
			}
			auto &triggerCharsVec = Editor::getInstance().getResources().getLspClient().triggerChars;
			if (std::find(triggerCharsVec.begin(), triggerCharsVec.end(), charAt) != triggerCharsVec.end()) {
				printf("%c \n", charAt);
				Editor::getInstance().getResources().getLspClient().requestCompletion(resource->fullFilePath,
																					  cursorPos);
				requestEnable = false;
			}

			if (!requestEnable) {
				textEdit->completionList->visible = false;
			}
		}
	});
	textEdit->onReplacedAll.connect([this](edui::TextEditReplaceAll query) {
		auto cmd = std::make_unique<TextEditReplaceAllCommand>();
		cmd->textEdit = this->textEdit.get();
		cmd->replaceAllQuery = query;
		exec(std::move(cmd), false);
	});
	textEdit->onKeyPress.connect([this](KeyboardKey key, edui::KeyModifier mod) {
		if (key == KEY_F && mod.ctrl) {
			openWindow();
		}
	});

	textEdit->onMouseIdledAt.connect([this](edui::CursorPosition cursorPos) {
		Editor::getInstance().getResources().getLspClient().requestHover(resource->fullFilePath, cursorPos);
	});
	/*
	textEdit->onCharEnter.connect([this](int codepoint, std::string_view str) {
		auto cursorPos = textEdit->getCursorPos();

		if (codepoint >= 65 && codepoint <= 90) {
			Editor::getInstance().getResources().getLspClient().requestCompletion(resource->fullFilePath, cursorPos);
		}
		if (codepoint >= 97 && codepoint <= 122) {
			Editor::getInstance().getResources().getLspClient().requestCompletion(resource->fullFilePath, cursorPos);
		}
	});
	*/

	statusBar = std::make_shared<edui::Label>();
	statusBar->setPosition({0, 0}, {1, -edui::EDUI_SECONDARY_HEIGHT});
	statusBar->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(statusBar);

	Editor::getInstance().getResources().getLspClient().hoverResponse.connect(
		[this](std::string content, edui::DiagnosticRange range) {
			if (!this->visible) return;

			std::string topKey = "```lua\n";
			size_t topBegin = content.find(topKey);
			std::string topEndKey = "```";
			size_t topEnd = content.find(topEndKey, topBegin + topKey.size());

			std::string top = content.substr(topBegin + topKey.size(), topEnd - (topBegin + topKey.size()));
			if (top.at(top.size() - 1) == '\n') {
				top.pop_back();
			}

			std::string bottomKey = "\n\n---\n\n";
			size_t bottomBegin = content.find(bottomKey);

			std::string bottom = "";
			if (bottomBegin != content.npos) {
				bottom = content.substr(bottomBegin + bottomKey.size());
			}

			std::string final = top;
			if (!bottom.empty()) {
				final = final.append("\n---\n" + bottom);
			}

			textEdit->showHoverInfo(final, range);
		});
	Editor::getInstance().getResources().getLspClient().completionResponse.connect(
		[this](std::vector<edui::CodeCompletion> list) { textEdit->showCompletions(list); });
}

void ScriptPanel::update() {
	FilePanel::update();

	auto cursorPos = textEdit->getCursorPos();
	auto text = TextFormat("%i:%i", cursorPos.row + 1, cursorPos.column + 1);
	statusBar->setText(text);

	if (!requestEnable) {
		requestEnable = true;
	}
}

void ScriptPanel::init() {
	std::string fileText = LoadFileText(resource->fullFilePath.c_str());

	auto content = getContentRect();
	textEdit->diagnosticUri = TextFormat("file://%s", resource->fullFilePath.c_str());
	textEdit->diagnosticsVec = &Editor::getInstance().getResources().getLspClient().getDiagnosticsMap();
	textEdit->calcRect(content);
	textEdit->setText(fileText);

	Editor::getInstance().getResources().getLspClient().didOpen(resource->fullFilePath, fileText);
}

void ScriptPanel::refresh() {}

void ScriptPanel::saveFile() {
	Editor::getInstance().getResources().getLspClient().willSave(resource->fullFilePath);

	SaveFileText(resource->fullFilePath.c_str(), textEdit->getText().data());
	dirty.invoke(false);

	Editor::getInstance().getResources().getLspClient().didSave(resource->fullFilePath,
																std::string(textEdit->getText()));
}

void ScriptPanel::onClose() {
	printf("%s is closing\n", resource->fullFilePath.c_str());
	Editor::getInstance().getResources().getLspClient().didClose(resource->fullFilePath);
}

void ScriptPanel::openWindow() {
	float windowHeight = (3 * edui::EDUI_SECONDARY_HEIGHT) + (3 * INTERFACE_SPACING);
	window = std::make_shared<TextFindWindow>();
	window->setPosition({0, 16}, {0, 0});
	window->setSize({0, static_cast<int>(rect.width - (16 * 2))}, {0, static_cast<int>(windowHeight)});
	window->calcRect(rect);

	window->setPosition({0, static_cast<int>(window->rect.x)}, {0, static_cast<int>(window->rect.y)});
	window->setSize({0, static_cast<int>(window->rect.width)}, {0, static_cast<int>(window->rect.height)});

	Editor::getInstance().getInterface().showTopWindow(window);

	// add(window, 1);

	window->onFindNext.connect([this](size_t n) {
		auto result = textEdit->findFrom(n, window->getFindInput());
		if (result) {
			window->start = textEdit->getCharPos();
		}
		Editor::getInstance().getInterface().getEdui().focusWidget(textEdit);
	});

	window->onFindPrevious.connect([this](size_t n) {
		auto result = textEdit->findFromLast(n, window->getFindInput());
		if (result) {
			window->start = textEdit->getCharPos();
		}
		Editor::getInstance().getInterface().getEdui().focusWidget(textEdit);
	});

	window->onReplace.connect([this](size_t n) {
		auto result = textEdit->findFrom(n, window->getFindInput());
		if (result) {
			window->start = textEdit->getCharPos();

			auto charPos = textEdit->getCharPos();
			auto replacement = window->getReplaceInput();
			auto find = window->getFindInput();
			textEdit->replaceText(charPos - find.size(), charPos, replacement);
		}

		Editor::getInstance().getInterface().getEdui().focusWidget(textEdit);
	});

	window->onReplaceAll.connect([this] {
		auto result = textEdit->findFrom(0, window->getFindInput());
		if (result) {
			auto replacement = window->getReplaceInput();
			auto find = window->getFindInput();
			textEdit->replaceAll(find, replacement);

			Editor::getInstance().getInterface().getEdui().focusWidget(textEdit);
		}
	});

	window->onDeleted.connect([this] { textEdit->keepCursorVisible = false; });

	textEdit->keepCursorVisible = true;
}
