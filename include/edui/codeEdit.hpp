#ifndef _EDUI_CODEEDIT_H
#define _EDUI_CODEEDIT_H

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "codeCompletionList.hpp"
#include "dropdownList.hpp"
#include "edui/syntaxHighlighter.hpp"
#include "edui/textEdit.hpp"
#include "edui/tooltip.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "signal.hpp"
#include "tree_sitter/api.h"
#include "tree_sitter/ts_node.hpp"
#include "tree_sitter/ts_parser.hpp"
#include "tree_sitter/ts_tree.hpp"
namespace edui {
struct DiagnosticPosition {
	int line = 0;
	int character = 0;
};

struct DiagnosticRange {
	DiagnosticPosition start;
	DiagnosticPosition end;
};

enum DiagnosticSeverity { DIAGNOSTIC_ERROR = 1, DIAGNOSTIC_WARNING, DIAGNOSTIC_INFO, DIAGNOSTIC_HINT };

struct CodeDiagnostic {
	DiagnosticRange range;
	std::string uri;
	std::string message;
	DiagnosticSeverity severity = DIAGNOSTIC_WARNING;
};

struct CodeCompletion {
	std::string label;
	TextEditQuery textEdit;
};

struct CodeEditRender : public TextEditRender {};

struct CodeEdit : public TextEdit {
	SignalT<CursorPosition> onMouseIdledAt;

	ts::Parser tsParser;
	ts::Tree tsTree;

	std::map<std::string, std::vector<CodeDiagnostic>> *diagnosticsVec = nullptr;
	std::string diagnosticUri = "";

	std::shared_ptr<CodeCompletionList> completionList = nullptr;

	CodeEdit();
	void update() override;

	void applyTheme(const mINI::INIStructure &struc) override;

	void mouseMoved(Vector2 mousePos, Vector2 relative) override;
	void leftMouseClicked() override;

	void setText(const std::string &newText) override;

	TextEditQuery replaceText(size_t startByte, size_t oldEndByte, std::string_view replacement,
							  bool invoke = true) override;
	void replaceAll(std::string_view find, std::string_view replacement, bool invoke = true) override;

	void indentLines(size_t firstRow, size_t lastRow, bool invoke) override;
	UnindentResult unindentLines(size_t firstRow, size_t lastRow, bool invoke) override;

	void showHoverInfo(std::string content, DiagnosticRange range);
	void showCompletions(std::vector<CodeCompletion> &list);
	void setTriggerChars(std::vector<char> &chars);

protected:
	void drawText(Vector2 textBegin) override;
	void handleArrowKeys(KeyboardKey key) override;
	void handleEnterTab(KeyboardKey key, KeyModifier mod) override;

private:
	SyntaxHighlighter highlighter;
	std::vector<Color> codepointColors = {};
	std::vector<size_t> lineStartCodepoints = {};
	void traverse(ts::Node &node, std::vector<size_t> &byteMap);

	TSPoint byteToTSPoint(size_t byte);
	std::vector<size_t> prepareByteMap();
	void reparseWholeText();

	void drawRangeUnderline(PosRange range, Color color);

	Rectangle lastTooltipRect = {0, 0, 0, 0};
	std::weak_ptr<Tooltip> tooltip;

	bool mouseIdled = false;
	bool hoverInfoShown = false;
	PosRange hoverInfoRange;
	std::shared_ptr<Tooltip> hoverTooltip = nullptr;

	std::vector<char> triggerChars = {};
	std::vector<CodeCompletion> completions = {};
	void insertCompletion(int id);
};
}  // namespace edui

#endif
