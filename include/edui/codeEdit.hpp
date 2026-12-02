#ifndef _EDUI_CODEEDIT_H
#define _EDUI_CODEEDIT_H

#include <cstddef>
#include <string_view>
#include <vector>

#include "edui/syntaxHighlighter.hpp"
#include "edui/textEdit.hpp"
#include "raylib.h"
#include "tree_sitter/api.h"
#include "tree_sitter/ts_node.hpp"
#include "tree_sitter/ts_parser.hpp"
#include "tree_sitter/ts_tree.hpp"
namespace edui {
struct CodeEditRender : public TextEditRender {};

struct CodeEdit : public TextEdit {
	ts::Parser tsParser;
	ts::Tree tsTree;

	CodeEdit();
	void applyTheme(const mINI::INIStructure &struc) override;

	void setText(const std::string &newText) override;

	TextEditQuery replaceText(size_t startByte, size_t oldEndByte, std::string_view replacement,
							  bool invoke = true) override;
	void replaceAll(std::string_view find, std::string_view replacement, bool invoke = true) override;

protected:
	void drawText(Vector2 textBegin) override;

private:
	SyntaxHighlighter highlighter;
	std::vector<Color> codepointColors = {};
	std::vector<size_t> lineStartCodepoints = {};
	void traverse(ts::Node &node, std::vector<size_t> &byteMap);

	TSPoint byteToTSPoint(size_t byte);
	std::vector<size_t> prepareByteMap();
};
}  // namespace edui

#endif
