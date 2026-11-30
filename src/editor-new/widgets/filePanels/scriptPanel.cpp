#include "widgets/filePanels/scriptPanel.hpp"

#include <memory>

#include "commands/textEditCommand.hpp"
#include "edui/codeEdit.hpp"
#include "edui/textEdit.hpp"
#include "raylib.h"

using namespace editor;

ScriptPanel::ScriptPanel() {
	textEdit = std::make_shared<edui::CodeEdit>();
	textEdit->setSize({1, 0}, {1, 0});
	add(textEdit);

	textEdit->onTextEdit.connect([this](edui::TextEditQuery a, edui::TextEditQuery b) {
		auto cmd = std::make_unique<TextEditCommand>();
		cmd->textEdit = this->textEdit.get();
		cmd->query = b;
		exec(std::move(cmd), false);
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
