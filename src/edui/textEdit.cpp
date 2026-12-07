#include "edui/textEdit.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "edui/gui.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "raymath.h"

using namespace edui;

edui::CharsRange TextEdit::CodepointsToCharsRange(std::string_view str, size_t start, size_t end) {
	edui::CharsRange range;

	const char *ptr = str.data();
	for (int i = 0; i < start; i++) {
		int codepointSize = 0;
		GetCodepoint(ptr, &codepointSize);
		ptr += codepointSize;
		range.start += codepointSize;
	}

	for (int i = start; i < end; i++) {
		int codepointSize = 0;
		GetCodepoint(ptr, &codepointSize);
		ptr += codepointSize;
		range.end += codepointSize;
	}
	range.end += range.start;

	return range;
}

TextEdit::TextEdit() {
	focusable = true;
	unfocusOnEnter = false;

	render = std::make_unique<TextEditRender>();
	render->padding = 2;

	scrollbar = std::make_shared<edui::VerticalScrollbar>();
	scrollbar->setPosition({1, static_cast<int>(-EDUI_DEFAULT_HEIGHT)}, {0, 0});
	scrollbar->setSize({0, static_cast<int>(EDUI_DEFAULT_HEIGHT)}, {1, 0});

	scrollbar->alternativeCalc = true;

	scrollbar->onValueChanged.connect([this](int newValue) {
		this->scissorY = newValue;
		auto &rend = render->as<TextEditRender>();
		float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
		cursorRect.y = rect.y + rend.padding + ((totalFontSize + 2) * cursorPos.row) - scissorY;
	});

	scrollbar->onMouseEntered.connect([this] { SetMouseCursor(MOUSE_CURSOR_DEFAULT); });
	scrollbar->onMouseLeft.connect([this] {
		auto checkRect = scissorContentRect;
		checkRect.x -= render->padding;
		checkRect.y -= render->padding;
		checkRect.height += render->padding * 2;
		checkRect.width += render->padding;

		if (CheckCollisionPointRec(GetMousePosition(), checkRect)) {
			SetMouseCursor(MOUSE_CURSOR_IBEAM);
		}
	});

	setText("");
}

TextEdit::~TextEdit() { unload(); }

void TextEdit::unload() {}

void TextEdit::applyTheme(const mINI::INIStructure &struc) {
	Widget::applyTheme(struc);

	scrollbar->applyTheme(struc);
	scrollbar->unfocused();
}

void TextEdit::onAdded() {
	auto &rend = render->as<TextEditRender>();

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	Vector2 measure = MeasureTextEx(*rend.font, "0", totalFontSize, spacing);
	const int widthMultiplier = 5;
	this->lineNumWidth = measure.x * widthMultiplier;
}

void TextEdit::setText(const std::string &newText) {
	this->text = newText;
	reloadLines();
}

void TextEdit::scrollToBottom() {
	if (!overflownY) return;
	scissorY = scrollMax;
	scrollbar->setValue(scissorY);
}

void TextEdit::setEditable(bool val) { this->editable = val; }

void TextEdit::showLineNumbers() { lineNumbers = true; }

bool TextEdit::findFrom(size_t n, std::string_view str) {
	size_t newCharPos = text.find(str, n);
	if (newCharPos == text.npos) {
		return false;
	}

	charPos = newCharPos + str.size();
	cursorPos = getPositionFromByte(charPos);
	setCursorRect();
	setOffset();
	fixScroll();

	return true;
}

bool TextEdit::findFromLast(size_t n, std::string_view str) {
	size_t newCharPos = text.rfind(str, n - str.size());
	if (newCharPos == text.npos) {
		return false;
	}

	charPos = newCharPos + str.size();
	cursorPos = getPositionFromByte(charPos);
	setCursorRect();
	setOffset();
	fixScroll();

	return true;
}

size_t TextEdit::getCharPos() { return charPos; }

CursorPosition TextEdit::getCursorPos() { return cursorPos; }

Rectangle TextEdit::getPosRangeRect(PosRange range) {
	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	int row = range.start.row;
	int startByte = lineStarts[row];
	int endByte = (lineStarts.size() > (row + 1)) ? lineStarts[row + 1] : text.size();

	std::string_view lineView(text.data() + startByte, endByte - startByte);
	auto bytes = CodepointsToCharsRange(lineView, range.start.column, range.end.column);

	if (bytes.start >= lineView.size()) return {};
	if (bytes.end >= lineView.size()) return {};

	std::string subA(lineView.substr(0, bytes.start));
	Vector2 measureA = MeasureTextEx(*rend.font, subA.c_str(), totalFontSize, spacing);

	std::string subB(lineView.substr(bytes.start, bytes.end - bytes.start));
	Vector2 measureB = MeasureTextEx(*rend.font, subB.c_str(), totalFontSize, spacing);

	Rectangle selectionRect = {(getTextBeginPos().x + measureA.x - scissorX),
							   (getTextBeginPos().y + ((totalFontSize + 2) * range.start.row) - scissorY), (measureB.x),
							   (totalFontSize + 2)};
	return selectionRect;
}

void TextEdit::update() {
	if (debounce > 0) {
		debounce--;
	}
	if (cursorDebounce > 0) {
		cursorDebounce--;
	} else {
		cursorDebounce = EDUI_TEXTEDIT_CURSOR_DEBOUNCE;
	}

	scrollbar->calcRect(rect);
	scrollbar->update();

	if (overflownY) {
		processPseudoChild(Gui::instance, scrollbar);
	}
}

void TextEdit::draw() {
	auto &rend = render->as<TextEditRender>();

	DrawRectangleRec(rect, rend.bgColor);

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	scissorContentRect = getPaddingRect();
	if (overflownY) {
		scissorContentRect.width -= EDUI_DEFAULT_HEIGHT;
	}

	if (lineNumbers) {
		float totalWidth = (lineNumWidth * 1.5f);
		Vector2 pointA = {rect.x + totalWidth, rect.y};
		Vector2 pointB = {rect.x + totalWidth, rect.y + rect.height};
		DrawLineV(pointA, pointB, rend.secondaryColor);
		// drawLineNumbers();
	}

	Vector2 textBegin = {rect.x + rend.padding - scissorX, rect.y + rend.padding - scissorY};

	BeginScissorMode(scissorContentRect.x, scissorContentRect.y, scissorContentRect.width, scissorContentRect.height);

	drawText(textBegin);

	if (lineNumbers) {
		float totalWidth = (lineNumWidth * 1.5f);
		DrawRectangleRec({rect.x, rect.y, totalWidth, rect.height}, rend.bgColor);
		drawLineNumbers();
	}

	if (hasSelection()) {
		drawSelection();
	}

	if (isFocused || keepCursorVisible) {
		drawCursor();
	}

	EndScissorMode();

	DrawRectangleLinesEx(rect, rend.border, rend.currentBorderColor);
	if (overflownY) {
		scrollbar->draw();
	}
}

void TextEdit::drawPosRange(PosRange range, Color color) {
	Rectangle selectionRect = getPosRangeRect(range);
	DrawRectangleRec(selectionRect, color);
}

Rectangle TextEdit::drawPosRangeUnderline(PosRange range, Color color) {
	Rectangle selectionRect = getPosRangeRect(range);
	Rectangle cover = selectionRect;
	selectionRect.y += selectionRect.height - 4;
	selectionRect.height = 4;
	DrawRectangleRec(selectionRect, color);

	return cover;
}

void TextEdit::drawText(Vector2 textBegin) {
	auto &rend = render->as<TextEditRender>();

	if (lineStarts.empty()) return;

	if (lineNumbers) {
		textBegin.x += lineNumWidth;
	}

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;
	float lineHeight = totalFontSize + 2.0f;

	int firstLine = scissorY / lineHeight;
	int visibleLinesCount = scissorContentRect.height / lineHeight;
	int lastLine = firstLine + visibleLinesCount;
	if (lastLine >= rowCount) lastLine = rowCount - 1;

	for (int row = firstLine; row <= lastLine; row++) {
		int startByte = lineStarts[row];
		int endByte = (lineStarts.size() > (row + 1)) ? lineStarts[row + 1] : text.size();

		Vector2 linePos = {textBegin.x, textBegin.y + (row * lineHeight)};
		std::string lineStr(text.data() + startByte, endByte - startByte);
		DrawTextEx(*rend.font, lineStr.c_str(), linePos, totalFontSize, spacing, rend.borderColor);
	}
}

void TextEdit::drawLineNumbers() {
	auto &rend = render->as<TextEditRender>();
	Vector2 numBegin = {rect.x + rend.padding, rect.y + rend.padding - scissorY};

	if (lineStarts.empty()) return;

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;
	float lineHeight = totalFontSize + 2.0f;

	int firstLine = scissorY / lineHeight;
	int visibleLinesCount = scissorContentRect.height / lineHeight;
	int lastLine = firstLine + visibleLinesCount;
	if (lastLine >= rowCount) lastLine = rowCount - 1;

	for (int row = firstLine; row <= lastLine; row++) {
		auto numText = TextFormat("%i", row + 1);
		Vector2 measure = MeasureTextEx(*rend.font, numText, totalFontSize, spacing);
		Vector2 numPos = {numBegin.x + (lineNumWidth - measure.x), numBegin.y + (row * lineHeight)};
		DrawTextEx(*rend.font, numText, numPos, totalFontSize, spacing, rend.borderColor);
	}
}

void TextEdit::leftMouseClicked() {
	if (!visible) return;
	if (!mouseIsInRect()) return;
	if (CheckCollisionPointRec(GetMousePosition(), scissorContentRect)) {
		setCursorFromMouse();
		mouseHeld = true;
	}
}

void TextEdit::leftMouseReleased() { mouseHeld = false; }

void TextEdit::mouseEntered() {
	if (!visible) return;
	if (overflownY) {
		auto checkRect = scissorContentRect;
		checkRect.x -= render->padding;
		checkRect.y -= render->padding;
		checkRect.height += render->padding * 2;
		checkRect.width += render->padding;
		if (CheckCollisionPointRec(GetMousePosition(), scissorContentRect)) {
			SetMouseCursor(MOUSE_CURSOR_IBEAM);
		}
	} else {
		SetMouseCursor(MOUSE_CURSOR_IBEAM);
	}
	Widget::mouseEntered();
}

void TextEdit::mouseLeft() {
	SetMouseCursor(MOUSE_CURSOR_DEFAULT);
	Widget::mouseLeft();
}

void TextEdit::mouseMoved(Vector2 mousePos, Vector2 relative) {
	if (mouseHeld) {
		auto pos = getPositionFromMouse();

		auto lineCharsRange = getLineCharsRange(pos.row);
		std::string_view lineView(text.data() + lineCharsRange.start, lineCharsRange.end - lineCharsRange.start);

		auto range = CodepointsToCharsRange(lineView, 0, pos.column);
		this->selectEnd = pos;
		this->cursorPos = pos;
		setCursorRect();
		calcCharPos(cursorPos.row, cursorPos.column);
	}
}

void TextEdit::drawCursor() {
	if (cursorDebounce == 0) {
		cursorFrame = !cursorFrame;
	}

	if (cursorFrame) {
		auto &rend = render->as<TextEditRender>();
		DrawRectangleRec(cursorRect, rend.borderColor);
	}
}

TextEditQuery TextEdit::replaceText(size_t startByte, size_t oldEndByte, std::string_view replacement, bool invoke) {
	if (startByte < 0) startByte = 0;
	if (oldEndByte > text.size()) oldEndByte = text.size();
	if (startByte > text.size()) startByte = text.size();

	TextEditQuery edit;
	edit.startByte = startByte;
	edit.oldEndByte = oldEndByte;
	edit.replacement = std::string(replacement);
	edit.removedText = text.substr(startByte, oldEndByte - startByte);
	edit.beforeCursor = cursorPos;
	edit.beforeChar = charPos;

	size_t newEndByte = startByte + replacement.size();
	text.replace(startByte, oldEndByte - startByte, replacement);
	reloadLines();

	edit.afterChar = newEndByte;
	edit.afterCursor = getPositionFromByte(newEndByte);

	charPos = newEndByte;
	cursorPos = edit.afterCursor;
	resetSelection();
	setCursorRect();

	onTextChange.invoke(text);
	if (invoke) {
		onTextEdit.invoke(edit, edit);
	}

	return edit;
}

std::string_view TextEdit::getText() { return text; }

void TextEdit::replaceAll(std::string_view find, std::string_view replacement, bool invoke) {
	TextEditReplaceAll info;
	info.old = find;
	info.newStr = replacement;

	size_t findPos = text.find(find);
	while (findPos != text.npos) {
		auto query = replaceText(findPos, findPos + find.size(), replacement, false);
		info.queries.push_back(query);

		findPos = text.find(find, findPos + 1);
	}

	if (invoke) {
		onReplacedAll.invoke(info);
	}
}

Vector2 TextEdit::getTextBeginPos() {
	Vector2 pos = {scissorContentRect.x, scissorContentRect.y};
	if (lineNumbers) {
		auto &rend = render->as<TextEditRender>();
		pos.x += std::floor(lineNumWidth * 1.5f) + rend.padding;
	}
	return pos;
}

CharsRange TextEdit::getLineCharsRange(size_t row) {
	if (lineStarts.empty() || row >= rowCount) return {0, 0};

	size_t startByte = lineStarts[row];
	size_t endByte = (lineStarts.size() > (row + 1)) ? lineStarts[row + 1] : text.size();
	if (endByte > startByte && text[endByte - 1] == '\n') {
		endByte--;
	}

	return {startByte, endByte};
}

size_t TextEdit::getLineCodepointCount(int row) {
	if (lineStarts.empty() || row >= rowCount) return 0;

	auto chars = getLineCharsRange(row);

	char *lineBegin = text.data() + chars.start;
	char *lineEnd = text.data() + chars.end;

	int result = 0;
	while (lineBegin < lineEnd) {
		int codepointSize = 0;
		GetCodepoint(lineBegin, &codepointSize);

		result++;
		lineBegin += codepointSize;
	}
	return result;
}

std::string_view TextEdit::getLineView(int row) {
	auto range = getLineCharsRange(row);
	return std::string_view(text.data() + range.start, range.end - range.start);
}

void TextEdit::setCursorFromMouse() {
	this->cursorPos = getPositionFromMouse();
	this->selectStart = cursorPos;
	this->selectEnd = cursorPos;
	this->charPos = calcCharPos(cursorPos.row, cursorPos.column);
	setCursorRect();
}

CursorPosition TextEdit::getPositionFromMouse() {
	CursorPosition cursorPos = {0, 0};

	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	Vector2 mousePos = GetMousePosition();
	mousePos = Vector2Subtract(mousePos, getTextBeginPos());

	if (mousePos.x < 0 || mousePos.y < 0) return CursorPosition{0, 0};

	mousePos.y += scissorY;
	mousePos.x += scissorX;

	int row = static_cast<int>((mousePos.y / (totalFontSize + 2)));
	if (row >= rowCount) row = rowCount - 1;

	auto charsRange = getLineCharsRange(row);

	int col = 0;
	char *lineBegin = text.data() + charsRange.start;
	char *lineEnd = text.data() + charsRange.end;

	float totalMeasure = 0;
	while (lineBegin < lineEnd) {
		int codepointSize = 0;
		int codepoint = GetCodepoint(lineBegin, &codepointSize);

		char buffer[8] = {0};
		memcpy(buffer, lineBegin, codepointSize);

		Vector2 measure = MeasureTextEx(*rend.font, buffer, totalFontSize, spacing);
		totalMeasure += measure.x;
		if (totalMeasure > mousePos.x) {
			break;
		}

		col++;
		lineBegin += codepointSize;
	}

	cursorPos.row = row;
	cursorPos.column = col;

	return cursorPos;
}

CursorPosition TextEdit::getPositionFromByte(size_t byte) {
	auto rowIt = std::upper_bound(lineStarts.begin(), lineStarts.end(), byte);
	size_t row = (rowIt == lineStarts.begin()) ? 0 : std::distance(lineStarts.begin(), rowIt) - 1;

	size_t startByte = lineStarts[row];
	char *lineBegin = text.data() + startByte;
	char *lineEnd = text.data() + byte;

	int col = 0;
	while (lineBegin < lineEnd) {
		int codepointSize = 0;
		GetCodepoint(lineBegin, &codepointSize);

		col++;
		lineBegin += codepointSize;
	}

	return {static_cast<uint16_t>(row), static_cast<uint16_t>(col)};
}

void TextEdit::setCursorRect() {
	int row = cursorPos.row;

	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;
	float lineHeight = totalFontSize + 2;

	int startByte = lineStarts[row];
	int endByte = (lineStarts.size() > (row + 1)) ? lineStarts[row + 1] : text.size();

	std::string_view lineView(text.data() + startByte, endByte - startByte);
	auto range = CodepointsToCharsRange(lineView, 0, cursorPos.column);

	int firstLine = scissorY / lineHeight;
	float textBegin = -(firstLine * lineHeight);
	std::string prefix(lineView.substr(0, range.end));
	Vector2 subMeasure = MeasureTextEx(*rend.font, prefix.c_str(), totalFontSize, spacing);
	cursorRect.x = getTextBeginPos().x + subMeasure.x - scissorX;
	cursorRect.y = getTextBeginPos().y + (lineHeight * cursorPos.row) - scissorY;
	cursorRect.height = totalFontSize;

	setOffset();
}

size_t TextEdit::calcCharPos(size_t row, size_t col) {
	if (lineStarts.empty()) return 0;

	if (col > getLineCodepointCount(row)) {
		col = getLineCodepointCount(row);
	}

	row = std::min(row, lineStarts.size() - 1);

	int startByte = lineStarts[row];
	int endByte = (lineStarts.size() > (row + 1)) ? lineStarts[row + 1] : text.size();

	auto range = CodepointsToCharsRange(getLineView(row), 0, col);
	int result = startByte + range.end;
	return result;
}

void TextEdit::reloadLines() {
	lineStarts.clear();
	lineStarts.push_back(0);
	for (size_t i = 0; i < text.size(); i++) {
		if (text.at(i) == '\n') {
			lineStarts.push_back(i + 1);
		}
	}
	rowCount = lineStarts.size();

	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;

	float lineHeight = totalFontSize + 2;
	float contentHeight = lineHeight * rowCount;
	scissorContentRect = getPaddingRect();

	if (overflownY) {
		scissorContentRect.width -= EDUI_DEFAULT_HEIGHT;
	}

	if (contentHeight > scissorContentRect.height) {
		overflownY = true;
		scrollMax = contentHeight - scissorContentRect.height;
	} else {
		overflownY = false;
	}

	scrollbar->maxContent = contentHeight;
	scrollbar->visible = overflownY;
	scrollbar->setMaxScroll(scrollMax);

	fixScroll();
}

void TextEdit::fixScroll() {
	if (scissorY <= 0.0f) {
		scissorY = 0;
		scrollbar->setValue(-scissorY);
		return;
	}

	if (scissorY > scrollMax) {
		scissorY = scrollMax;
		scrollbar->setValue(-scissorY);
		return;
	}

	scrollbar->setValue(-scissorY);
}

bool TextEdit::hasSelection() { return (selectStart.row != selectEnd.row) || (selectStart.column != selectEnd.column); }

PosRange TextEdit::normalizeSelection() {
	PosRange result = {selectStart, selectEnd};

	if (selectStart.row == selectEnd.row) {
		if (selectEnd.column < selectStart.column) std::swap(result.start, result.end);
	} else if (selectEnd.row < selectStart.row) {
		std::swap(result.start, result.end);
	}

	return result;
}

void TextEdit::drawSelectionLine(PosRange range) { drawPosRange(range, Fade(GRAY, 0.5f)); }

void TextEdit::drawSelection() {
	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	auto range = normalizeSelection();
	int row = range.start.row;

	size_t firstLineEnd = (range.start.row == range.end.row) ? range.end.column : getLineCodepointCount(row);
	PosRange firstRange = {range.start, {range.start.row, static_cast<uint16_t>(firstLineEnd)}};
	drawSelectionLine(firstRange);

	for (size_t iRow = (range.start.row + 1); iRow < (range.end.row); iRow++) {
		PosRange iRange = {{static_cast<uint16_t>(iRow), 0},
						   {static_cast<uint16_t>(iRow), static_cast<uint16_t>(getLineCodepointCount(iRow))}};
		drawSelectionLine(iRange);
	}

	if (range.start.row != range.end.row) {
		PosRange lastRange = {{range.end.row, 0}, range.end};
		drawSelectionLine(lastRange);
	}
}

void TextEdit::resetSelection() { selectStart = selectEnd; }

void TextEdit::replaceSelection(std::string_view str) {
	auto selectNormalized = normalizeSelection();

	size_t selectStartByte = calcCharPos(selectNormalized.start.row, selectNormalized.start.column);
	size_t selectEndByte = calcCharPos(selectNormalized.end.row, selectNormalized.end.column);

	charPos = selectStartByte;
	cursorPos = selectNormalized.start;

	replaceText(selectStartByte, selectEndByte, str);
	setCursorRect();
	resetSelection();
}

void TextEdit::indentLines(size_t firstRow, size_t lastRow, bool invoke) {
	std::string tab(TEXTEDIT_TAB_WIDTH, 0x20);

	size_t addedBytes = 0;
	for (size_t i = firstRow; i <= lastRow; i++) {
		size_t lineStart = lineStarts[i] + addedBytes;
		text.replace(lineStart, 0, tab);
		addedBytes += TEXTEDIT_TAB_WIDTH;
	}

	onTextChange.invoke(text);

	if (invoke) {
		onIndent.invoke({firstRow, lastRow, MODE_INDENT});
	}

	reloadLines();
}

UnindentResult TextEdit::unindentLines(size_t firstRow, size_t lastRow, bool invoke) {
	UnindentResult res;

	size_t addedBytes = 0;
	for (size_t i = firstRow; i <= lastRow; i++) {
		size_t lineStart = lineStarts[i] - addedBytes;

		short count = 0;
		for (int j = 0; j < TEXTEDIT_TAB_WIDTH; j++) {
			char &c = text.at(lineStart + j);
			if (c == 0x20) {
				count++;
			}
		}
		if (count == TEXTEDIT_TAB_WIDTH) {
			if (i == firstRow) {
				res.firstRowAffected = true;
			}
			if (i == lastRow) {
				res.lastRowAffected = true;
			}

			text.replace(lineStart, TEXTEDIT_TAB_WIDTH, "");
			addedBytes += TEXTEDIT_TAB_WIDTH;
		}
	}
	reloadLines();

	onTextChange.invoke(text);

	if (invoke) {
		if (res.firstRowAffected || res.lastRowAffected) {
			onIndent.invoke({firstRow, lastRow, MODE_UNINDENT});
		}
	}

	return res;
}

void TextEdit::setOffset() {
	auto paddingRect = scissorContentRect;
	if (lineNumbers) {
		auto textBegin = getTextBeginPos();
		paddingRect.x = textBegin.x;
		paddingRect.width -= std::floor(lineNumWidth) * 1.5f;
	}

	// x
	if ((cursorRect.x + cursorRect.width) > (paddingRect.x + paddingRect.width)) {
		float diff = (cursorRect.x + cursorRect.width) - (paddingRect.x + paddingRect.width);
		scissorX += diff;
		cursorRect.x -= diff;
	}
	if (cursorRect.x < paddingRect.x) {
		float diff = paddingRect.x - cursorRect.x;
		scissorX -= diff;
		cursorRect.x += diff;
	}

	if (scissorX < 0) {
		scissorX = 0;
		cursorRect.x = paddingRect.x;
	}

	// y
	if ((cursorRect.y + cursorRect.height) > (paddingRect.y + paddingRect.height)) {
		float diff = (cursorRect.y + cursorRect.height) - (paddingRect.y + paddingRect.height);
		scissorY += diff;
		cursorRect.y -= diff;

		scrollbar->setValue(scissorY);
	}
	if (cursorRect.y < paddingRect.y) {
		float diff = paddingRect.y - cursorRect.y;
		scissorY -= diff;
		cursorRect.y += diff;

		scrollbar->setValue(scissorY);
	}

	if (scissorY > scrollMax) {
		float diff = (paddingRect.y + paddingRect.height) - (cursorRect.y + cursorRect.height);
		scissorY -= diff;
	}
	if (scissorY < 0) {
		scissorY = 0;
		scrollbar->setValue(scissorY);
	}
}

void TextEdit::handleArrowKeys(KeyboardKey key) {
	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	Vector2 charMeasure = {0, 0};

	// left key
	if (key == KEY_LEFT) {
		if (charPos > 0) {
			int size = 0;
			char *ptr = text.data() + charPos;

			GetCodepointPrevious(ptr, &size);
			charPos -= size;

			cursorPos.column--;

			std::string sub = TextSubtext(text.c_str(), charPos, size);
			charMeasure = MeasureTextEx(*rend.font, sub.c_str(), totalFontSize, spacing);
			charMeasure.x *= -1;

			if (text.at(charPos) == '\n') {
				cursorPos.row--;
				cursorPos.column = getLineCodepointCount(cursorPos.row);
				setCursorRect();
			}
		}
	}

	// right key
	if (key == KEY_RIGHT) {
		if (charPos < text.size()) {
			int size = 0;
			char *ptr = &text.at(charPos);

			GetCodepoint(ptr, &size);
			charPos += size;

			cursorPos.column++;

			std::string sub = TextSubtext(text.c_str(), charPos - size, size);
			charMeasure = MeasureTextEx(*rend.font, sub.c_str(), totalFontSize, spacing);

			if (text.at(charPos - 1) == '\n') {
				cursorPos.row++;
				cursorPos.column = 0;
				setCursorRect();
			}
		}
	}

	if (key == KEY_LEFT || key == KEY_RIGHT) {
		cursorRect.x += charMeasure.x;
		resetSelection();
	}

	// up
	if (key == KEY_UP) {
		if (cursorPos.row > 0) {
			cursorPos.row--;
			charPos = calcCharPos(cursorPos.row, cursorPos.column);
			setCursorRect();
		}
		resetSelection();
	}

	// down
	if (key == KEY_DOWN) {
		if (cursorPos.row < (rowCount - 1)) {
			cursorPos.row++;
			charPos = calcCharPos(cursorPos.row, cursorPos.column);
			setCursorRect();
		}
		resetSelection();
	}

	setOffset();
}

void TextEdit::handleDeletionKeys(KeyboardKey key) {
	if (key == KEY_BACKSPACE) {
		if (charPos > 0) {
			if (hasSelection()) {
				replaceSelection("");
				return;
			}

			int size = 0;
			char *ptr = text.data() + charPos;
			GetCodepointPrevious(ptr, &size);

			bool check = true;
			for (int i = 0; i < TEXTEDIT_TAB_WIDTH; i++) {
				ptr--;
				if (*ptr != ' ') {
					check = false;
				}
			}

			if (check) {
				size = 4;
			}

			replaceText(charPos - size, charPos, "");
		}
	}

	if (key == KEY_DELETE) {
		if (charPos > 0) {
			if (hasSelection()) {
				replaceSelection("");
				return;
			}

			int size = 0;
			char *ptr = text.data() + charPos;
			GetCodepoint(ptr, &size);

			replaceText(charPos, charPos + size, "");
		}
	}
}

void TextEdit::handleEnterTab(KeyboardKey key, KeyModifier mod) {
	if (key == KEY_ENTER) {
		if (!editable) return;
		if (hasSelection()) {
			replaceSelection("\n");
		} else {
			std::string replacement = "\n";
			int spaceCount = 0;
			for (int byte = lineStarts[cursorPos.row]; byte < charPos; byte++) {
				if (text.at(byte) == 0x20) {
					spaceCount++;
				} else
					break;
			}
			if (spaceCount % TEXTEDIT_TAB_WIDTH == 0) {
				for (int i = 0; i < spaceCount / TEXTEDIT_TAB_WIDTH; i++) {
					std::string tab(TEXTEDIT_TAB_WIDTH, 0x20);
					replacement = replacement.append(tab);
				}
			}

			int size = 0;
			char *ptr = text.data() + charPos;
			GetCodepoint(ptr, &size);
			replaceText(charPos, charPos, replacement);
		}
	}

	if (key == KEY_TAB) {
		if (!editable) return;

		std::string tab(TEXTEDIT_TAB_WIDTH, 0x20);
		if (hasSelection()) {
			if (selectStart.row == selectEnd.row) {
				replaceSelection(tab);
			} else {
				auto range = normalizeSelection();

				if (mod.shift) {
					auto res = unindentLines(range.start.row, range.end.row, true);

					if (res.firstRowAffected) {
						range.start.column -= TEXTEDIT_TAB_WIDTH;
						if (range.start.column < 0) range.start.column = 0;
					}

					if (res.lastRowAffected) {
						range.end.column -= TEXTEDIT_TAB_WIDTH;
						if (range.end.column < 0) range.end.column = 0;
					}

					selectStart = range.start;
					selectEnd = range.end;

					cursorPos = range.start;
					charPos = calcCharPos(cursorPos.row, cursorPos.column);
					setCursorRect();
				} else {
					indentLines(range.start.row, range.end.row, true);

					range.start.column += TEXTEDIT_TAB_WIDTH;
					range.end.column += TEXTEDIT_TAB_WIDTH;

					selectStart = range.start;
					selectEnd = range.end;

					cursorPos = range.start;
					charPos = calcCharPos(cursorPos.row, cursorPos.column);
					setCursorRect();
				}
			}
		} else {
			replaceText(charPos, charPos, tab);
		}
	}
}

void TextEdit::handleSelectionKeys(KeyboardKey key, KeyModifier mod) {
	auto selectNormalized = normalizeSelection();

	size_t selectStartByte = calcCharPos(selectNormalized.start.row, selectNormalized.start.column);
	size_t selectEndByte = calcCharPos(selectNormalized.end.row, selectNormalized.end.column);

	std::string selectionText = TextSubtext(text.c_str(), selectStartByte, selectEndByte - selectStartByte);

	if (key == KEY_C && mod.ctrl) {
		if (hasSelection()) {
			SetClipboardText(selectionText.c_str());
		}
	}
	if (key == KEY_V && mod.ctrl) {
		if (!editable) return;
		if (GetClipboardText() == NULL) return;

		std::string clipboard = GetClipboardText();

		if (hasSelection()) {
			replaceSelection(clipboard);
		} else {
			replaceText(charPos, charPos, clipboard);
		}
	}
	if (key == KEY_X && mod.ctrl) {
		if (!editable) return;
		if (hasSelection()) {
			SetClipboardText(selectionText.c_str());

			replaceSelection("");
		}
	}
	if (key == KEY_A && mod.ctrl) {
		selectStart.row = 0;
		selectStart.column = 0;

		selectEnd.row = rowCount - 1;
		selectEnd.column = getLineCodepointCount(rowCount - 1);

		cursorPos = selectEnd;
		setCursorRect();
		charPos = calcCharPos(cursorPos.row, cursorPos.column);
	}
}

void TextEdit::keyPressed(KeyboardKey key, KeyModifier mod, bool held) {
	if (!visible) return;
	if (key != KEY_NULL) {
		cursorFrame = true;
	}
	if (!held) {
		// home
		if (key == KEY_HOME || (key == KEY_KP_7 && mod.numlock)) {
			auto lineView = getLineView(cursorPos.row);
			size_t res = 0;
			size_t i = 0;
			bool found = false;
			for (auto &c : lineView) {
				if (c != ' ' && c != '\t') {
					found = true;
					break;
				}
				i++;
			}
			if (found) {
				res = i;
			}

			cursorPos.column = res;
			charPos = calcCharPos(cursorPos.row, cursorPos.column);
			setCursorRect();
		}

		// end
		if (key == KEY_END || (key == KEY_KP_1 && mod.numlock)) {
			cursorPos.column = getLineCodepointCount(cursorPos.row);
			charPos = calcCharPos(cursorPos.row, cursorPos.column);
			setCursorRect();
		}

		handleSelectionKeys(key, mod);

		onKeyPress.invoke(key, mod);
	}

	bool val = !held || debounce == 0;

	if (val) {
		handleArrowKeys(key);
		handleDeletionKeys(key);
		handleEnterTab(key, mod);

		debounce = EDUI_TEXTEDIT_DEBOUNCE;
	}
}

void TextEdit::charEntered(int codepoint, std::string_view str) {
	if (!editable) return;

	if (hasSelection()) {
		replaceSelection(str);
	} else {
		replaceText(charPos, charPos, str);
		setOffset();
	}

	Widget::charEntered(codepoint, str);
	onCharEnter.invoke(codepoint, str);
}

void TextEdit::scrolled(float mouseWheel) {
	if (!visible) return;
	if (!overflownY) return;
	if (mouseWheel == 0) return;

	float added = (mouseWheel * EDUI_TEXTEDIT_SCROLLSCPEED);
	added *= TEXTEDIT_SCROLL_MULTIPLIER;

	auto &rend = render->as<TextEditRender>();
	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;

	if ((scissorY - added) < 0.0f) {
		scissorY = 0;
		cursorRect.y = rect.y + rend.padding + ((totalFontSize + 2) * cursorPos.row) - scissorY;

		scrollbar->setValue(scissorY);
		return;
	}

	if ((scissorY - added) > scrollMax) {
		scissorY = scrollMax;
		cursorRect.y = rect.y + rend.padding + ((totalFontSize + 2) * cursorPos.row) - scissorY;

		scrollbar->setValue(scissorY);
		return;
	}

	scissorY -= added;
	cursorRect.y += added;

	scrollbar->setValue(scissorY);
}
