#ifndef _EDITOR_COMMANDS_TEXTEDITREPLACEALLCOMMAND_H
#define _EDITOR_COMMANDS_TEXTEDITREPLACEALLCOMMAND_H

#include "edui/textEdit.hpp"
#include "utils/command.hpp"
namespace editor {
struct TextEditReplaceAllCommand : public Command {
	edui::TextEdit *textEdit;
	edui::TextEditReplaceAll replaceAllQuery;

	void execute() override { textEdit->replaceAll(replaceAllQuery.old, replaceAllQuery.newStr, false); };

	void undo() override { textEdit->replaceAll(replaceAllQuery.newStr, replaceAllQuery.old, false); };
};
}  // namespace editor

#endif
