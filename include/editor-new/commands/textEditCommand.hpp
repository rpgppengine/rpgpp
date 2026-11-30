#ifndef _EDITOR_COMMANDS_TEXTEDITCOMMAND_H
#define _EDITOR_COMMANDS_TEXTEDITCOMMAND_H

#include "edui/textEdit.hpp"
#include "utils/command.hpp"
namespace editor {
struct TextEditCommand : public Command {
	edui::TextEdit *textEdit;
	edui::TextEditQuery query;

	TextEditCommand() {}

	void execute() override { textEdit->replaceText(query.startByte, query.oldEndByte, query.replacement, false); }

	void undo() override {
		textEdit->replaceText(query.startByte, query.startByte + query.replacement.size(), query.removedText, false);
	}
};
}  // namespace editor

#endif
