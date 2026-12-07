#ifndef _EDITOR_COMMANDS_TEXTEDITINDENTCOMMAND_H
#define _EDITOR_COMMANDS_TEXTEDITINDENTCOMMAND_H

#include "edui/textEdit.hpp"
#include "utils/command.hpp"
namespace editor {
struct TextEditIndentCommand : public Command {
	edui::TextEdit *textEdit;
	edui::TextEditIndentQuery indentQuery;

	void execute() override {
		if (indentQuery.mode == edui::MODE_INDENT) {
			textEdit->indentLines(indentQuery.firstRow, indentQuery.lastRow, false);
		} else {
			textEdit->unindentLines(indentQuery.firstRow, indentQuery.lastRow, false);
		}
	};

	void undo() override {
		if (indentQuery.mode == edui::MODE_INDENT) {
			textEdit->unindentLines(indentQuery.firstRow, indentQuery.lastRow, false);
		} else {
			textEdit->indentLines(indentQuery.firstRow, indentQuery.lastRow, false);
		}
	};
};
}  // namespace editor

#endif
