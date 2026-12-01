#include "widgets/filePanels/scriptPanel.hpp"

#include <cstddef>
#include <memory>

#include "commands/textEditCommand.hpp"
#include "editor.hpp"
#include "edui/codeEdit.hpp"
#include "edui/textEdit.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "services/interface.hpp"
#include "widgets/windows/textFindWindow.hpp"

using namespace editor;

ScriptPanel::ScriptPanel() {
	textEdit = std::make_shared<edui::CodeEdit>();
	textEdit->setSize({1, 0}, {1, 0});
	textEdit->showLineNumbers();
	add(textEdit);

	textEdit->onTextEdit.connect([this](edui::TextEditQuery a, edui::TextEditQuery b) {
		auto cmd = std::make_unique<TextEditCommand>();
		cmd->textEdit = this->textEdit.get();
		cmd->query = b;
		exec(std::move(cmd), false);
	});
	textEdit->onKeyPress.connect([this](KeyboardKey key, edui::KeyModifier mod) {
		if (key == KEY_F && mod.ctrl) {
			openWindow();
		}
	});
}

void ScriptPanel::init() {
	auto content = getContentRect();
	textEdit->calcRect(content);
	textEdit->setText(LoadFileText(resource->fullFilePath.c_str()));
}

void ScriptPanel::refresh() {}

void ScriptPanel::saveFile() {
	SaveFileText(resource->fullFilePath.c_str(), textEdit->getText().data());
	dirty.invoke(false);
}

void ScriptPanel::openWindow() {
	float windowHeight = (3 * edui::EDUI_SECONDARY_HEIGHT) + (3 * INTERFACE_SPACING);
	window = std::make_shared<TextFindWindow>();
	window->setPosition({0, 16}, {0, 16});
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
}
