#ifndef _EDUI_TEXTEDIT_H
#define _EDUI_TEXTEDIT_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "edui/label.hpp"
#include "edui/verticalScrollbar.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "signal.hpp"

namespace edui {
struct CursorPosition {
	uint16_t row = 0;
	uint16_t column = 0;
};

struct CharsRange {
	size_t start = 0;
	size_t end = 0;
};

struct PosRange {
	CursorPosition start;
	CursorPosition end;
};

struct TextEditQuery {
	size_t startByte;
	size_t oldEndByte;
	std::string replacement;
	std::string removedText;
	CursorPosition beforeCursor = {0, 0};
	CursorPosition afterCursor = {0, 0};
	size_t beforeChar = 0;
	size_t afterChar = 0;
};

struct TextEditReplaceAll {
	std::vector<TextEditQuery> queries;
	std::string old;
	std::string newStr;
};

struct TextEditMultiQuery {
	std::vector<TextEditQuery> queries;
};

enum IndentMode { MODE_INDENT, MODE_UNINDENT };

struct TextEditIndentQuery {
	size_t firstRow;
	size_t lastRow;
	IndentMode mode;
};

struct UnindentResult {
	bool firstRowAffected;
	bool lastRowAffected;
};

struct TextEditRender : public LabelRender {};

const float TEXTEDIT_SCROLL_MULTIPLIER = 4;
const int TEXTEDIT_TAB_WIDTH = 4;

/* A widget which displays multiline text and allows input. Is not meant for handling larger files. */
struct TextEdit : public Widget {
	const float EDUI_TEXTEDIT_CURSOR_WIDTH = 4;
	const short EDUI_TEXTEDIT_DEBOUNCE = 5;
	const float EDUI_TEXTEDIT_SCROLLSCPEED = 8;
	const short EDUI_TEXTEDIT_CURSOR_DEBOUNCE = 30;

	SignalT2<TextEditQuery, TextEditQuery> onTextEdit;
	SignalT<std::string_view> onTextChange;
	SignalT<TextEditReplaceAll> onReplacedAll;
	SignalT<TextEditIndentQuery> onIndent;
	SignalT2<KeyboardKey, KeyModifier> onKeyPress;
	SignalT2<int, std::string_view> onCharEnter;

	std::shared_ptr<edui::VerticalScrollbar> scrollbar;

	bool keepCursorVisible = false;

	TextEdit();
	~TextEdit();
	void applyTheme(const mINI::INIStructure &struc) override;
	void onAdded() override;

	virtual void setText(const std::string &newText);
	void scrollToBottom();
	void setEditable(bool val);
	void showLineNumbers();
	bool findFrom(size_t n, std::string_view str);
	bool findFromLast(size_t n, std::string_view str);
	size_t getCharPos();
	CursorPosition getCursorPos();
	Rectangle getPosRangeRect(PosRange range);

	virtual TextEditQuery replaceText(size_t startByte, size_t oldEndByte, std::string_view replacement,
									  bool invoke = true);
	std::string_view getText();
	virtual void replaceAll(std::string_view find, std::string_view replacement, bool invoke = true);

	virtual void indentLines(size_t firstRow, size_t lastRow, bool invoke);
	virtual UnindentResult unindentLines(size_t firstRow, size_t lastRow, bool invoke);

	void update() override;
	void draw() override;

	void leftMouseClicked() override;
	void leftMouseReleased() override;

	void keyPressed(KeyboardKey key, KeyModifier mod, bool held) override;
	virtual void charEntered(int codepoint, std::string_view str) override;

	void mouseEntered() override;
	void mouseLeft() override;
	void mouseMoved(Vector2 mousePos, Vector2 relative) override;

	void scrolled(float mouseWheel) override;

	void unload();

protected:
	bool editable = true;

	short debounce = 0;
	short cursorDebounce = EDUI_TEXTEDIT_CURSOR_DEBOUNCE;
	bool cursorFrame = true;

	Rectangle scissorContentRect;
	float scissorX = 0;
	float scissorY = 0;

	float scrollMax = 0.0f;
	bool overflownY = false;

	bool lineNumbers = false;
	float lineNumWidth = 0;

	std::string text = "";
	int rowCount = 0;
	std::vector<size_t> lineStarts;

	CursorPosition cursorPos;
	Rectangle cursorRect = {0, 0, EDUI_TEXTEDIT_CURSOR_WIDTH, 16};
	size_t charPos = 0;

	bool mouseHeld = false;
	CursorPosition selectStart;
	CursorPosition selectEnd;

	Vector2 getTextBeginPos();
	CharsRange getLineCharsRange(size_t row);
	size_t getLineCodepointCount(int row);
	std::string_view getLineView(int row);
	edui::CharsRange CodepointsToCharsRange(std::string_view str, size_t start, size_t end);

	void drawPosRange(PosRange range, Color color);
	Rectangle drawPosRangeUnderline(PosRange range, Color color);

	virtual void drawText(Vector2 textBegin);
	void drawLineNumbers();

	void drawCursor();
	void setCursorFromMouse();
	CursorPosition getPositionFromMouse();
	CursorPosition getPositionFromByte(size_t byte);
	size_t calcCharPos(size_t row, size_t col);
	void setCursorRect();
	void reloadLines();
	void fixScroll();

	bool hasSelection();
	PosRange normalizeSelection();
	void drawSelectionLine(PosRange range);
	void drawSelection();
	void resetSelection();
	void replaceSelection(std::string_view str);
	void setOffset();

	virtual void handleArrowKeys(KeyboardKey key);
	virtual void handleDeletionKeys(KeyboardKey key);
	virtual void handleEnterTab(KeyboardKey key, KeyModifier mod);
	virtual void handleSelectionKeys(KeyboardKey key, KeyModifier mod);
};
}  // namespace edui

#endif
