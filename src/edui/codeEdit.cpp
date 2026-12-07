#include "edui/codeEdit.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "button.hpp"
#include "codeCompletionList.hpp"
#include "dropdownList.hpp"
#include "edui/gui.hpp"
#include "edui/textEdit.hpp"
#include "raylib.h"
#include "raymath.h"
#include "tooltip.hpp"
#include "tree-sitter-lua.h"
#include "tree_sitter/api.h"
#include "tree_sitter/ts_tree_cursor.hpp"
#include "widget.hpp"

using namespace edui;

/// Taken from raylib
void DrawTextCode(Font font, const char *text, Vector2 position, float fontSize, float spacing,
				  std::vector<Color>::iterator &tint) {
	float textLineSpacing = 2;

	if (font.texture.id == 0) font = GetFontDefault();	// Security check in case of not valid font

	int size = TextLength(text);				   // Total size in bytes of the text, scanned by codepoints in loop

	float textOffsetY = 0;						   // Offset between lines (on linebreak '\n')
	float textOffsetX = 0.0f;					   // Offset X to next character to draw

	float scaleFactor = fontSize / font.baseSize;  // Character quad scaling factor

	int codepointCounter = 0;
	for (int i = 0; i < size;) {
		// Get next codepoint from byte string and glyph index in font
		int codepointByteCount = 0;
		int codepoint = GetCodepointNext(&text[i], &codepointByteCount);
		int index = GetGlyphIndex(font, codepoint);

		if (codepoint == '\n') {
			// NOTE: Line spacing is a global variable, use SetTextLineSpacing() to setup
			textOffsetY += (fontSize + textLineSpacing);
			textOffsetX = 0.0f;
		} else {
			if ((codepoint != ' ') && (codepoint != '\t')) {
				Color pointTint = tint[codepointCounter];
				DrawTextCodepoint(font, codepoint, Vector2{position.x + textOffsetX, position.y + textOffsetY},
								  fontSize, pointTint);
			}

			if (font.glyphs[index].advanceX == 0)
				textOffsetX += (font.recs[index].width * scaleFactor + spacing);
			else
				textOffsetX += ((float)font.glyphs[index].advanceX * scaleFactor + spacing);
		}

		i += codepointByteCount;  // Move text bytes counter to next codepoint
		codepointCounter++;
	}
}
////

CodeEdit::CodeEdit() : TextEdit() {
	render = std::make_unique<edui::CodeEditRender>();
	render->padding = 2;

	completionList = std::make_shared<CodeCompletionList>();
	completionList->visible = false;
	completionList->setSize({0, 240}, {0, 240});
	completionList->onItemClicked.connect([this](int item) { insertCompletion(item); });

	hoverTooltip = std::make_shared<Tooltip>();

	tsParser.setLanguage(tree_sitter_lua());
	tsTree = nullptr;

	onDeleted.connect([this] {
		completionList->markDelete();
		hoverTooltip->markDelete();

		if (auto sharedTooltip = tooltip.lock()) {
			sharedTooltip->markDelete();
		}
	});
}

void CodeEdit::update() {
	TextEdit::update();

	if (mouseIsInRect()) {
		auto mouseDelta = GetMouseDelta();
		if (Vector2Equals(mouseDelta, Vector2Zero()) && !mouseIdled) {
			mouseIdled = true;

			auto mouseCursorPos = getPositionFromMouse();
			onMouseIdledAt.invoke(mouseCursorPos);
		}
	}

	if (completionList->visible) {
		Rectangle rect = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
		completionList->calcRect(rect);

		completionList->update();

		processPseudoChild(Gui::instance, completionList);
	}
}

void CodeEdit::applyTheme(const mINI::INIStructure &struc) {
	TextEdit::applyTheme(struc);
	highlighter.colors.applyTheme(struc);

	if (tsTree.tree != nullptr) {
		auto node = tsTree.rootNode();
		auto byteMap = prepareByteMap();
		traverse(node, byteMap);
	}
}

void CodeEdit::mouseMoved(Vector2 mousePos, Vector2 relative) {
	TextEdit::mouseMoved(mousePos, relative);

	mouseIdled = false;
	hoverInfoShown = false;
	if (hoverTooltip != nullptr) {
		hoverTooltip->visible = false;
	}

	if (lastTooltipRect.x > 0) {
		if (!CheckCollisionPointRec(mousePos, lastTooltipRect)) {
			if (auto sharedTooltip = tooltip.lock()) {
				sharedTooltip->markDelete();
			}
			lastTooltipRect = {0, 0, 0, 0};
		}
	}
}

void CodeEdit::leftMouseClicked() {
	if (!completionList->visible && !completionList->mouseIsInRect()) {
		TextEdit::leftMouseClicked();
	}
	if (completionList->visible && !completionList->mouseIsInRect()) {
		completionList->visible = false;
		TextEdit::leftMouseClicked();
	}
}

void CodeEdit::setText(const std::string &newText) {
	TextEdit::setText(newText);
	reparseWholeText();
}

TextEditQuery CodeEdit::replaceText(size_t startByte, size_t oldEndByte, std::string_view replacement, bool invoke) {
	completionList->visible = false;

	TSInputEdit edit;
	edit.start_byte = startByte;
	edit.old_end_byte = oldEndByte;
	edit.new_end_byte = startByte + replacement.size();

	edit.start_point = byteToTSPoint(startByte);
	edit.old_end_point = byteToTSPoint(oldEndByte);

	auto query = TextEdit::replaceText(startByte, oldEndByte, replacement, invoke);

	edit.new_end_point = byteToTSPoint(edit.new_end_byte);

	if (tsTree.tree != nullptr) {
		tsTree.edit(&edit);
	}

	tsTree = tsParser.parseString(&tsTree, text);

	int count = GetCodepointCount(text.c_str());
	auto &rend = render->as<CodeEditRender>();
	codepointColors.assign(count, rend.textColor);
	auto node = tsTree.rootNode();
	auto byteMap = prepareByteMap();
	traverse(node, byteMap);

	return query;
}

void CodeEdit::replaceAll(std::string_view find, std::string_view replacement, bool invoke) {
	TextEditReplaceAll info;
	info.old = find;
	info.newStr = replacement;

	size_t findPos = text.find(find);
	while (findPos != text.npos) {
		auto query = TextEdit::replaceText(findPos, findPos + find.size(), replacement, false);
		info.queries.push_back(query);

		findPos = text.find(find, findPos + 1);
	}

	if (invoke) {
		onReplacedAll.invoke(info);
	}

	//
	reparseWholeText();
}

void CodeEdit::indentLines(size_t firstRow, size_t lastRow, bool invoke) {
	TextEdit::indentLines(firstRow, lastRow, invoke);
	reparseWholeText();
}

UnindentResult CodeEdit::unindentLines(size_t firstRow, size_t lastRow, bool invoke) {
	auto res = TextEdit::unindentLines(firstRow, lastRow, invoke);
	reparseWholeText();
	return res;
}

void CodeEdit::showHoverInfo(std::string content, DiagnosticRange range) {
	hoverInfoShown = true;

	hoverInfoRange.start.row = range.start.line;
	hoverInfoRange.start.column = range.start.character;
	hoverInfoRange.end.row = range.end.line;
	hoverInfoRange.end.column = range.end.character;

	hoverTooltip->visible = true;
	auto posRangeRect = getPosRangeRect(hoverInfoRange);
	hoverTooltip->setPosition({0, static_cast<int>(posRangeRect.x)},
							  {0, static_cast<int>(posRangeRect.y + posRangeRect.height)});
	hoverTooltip->setText(content);
	Gui::instance->add(hoverTooltip, layerId + 1);
}

void CodeEdit::showCompletions(std::vector<CodeCompletion> &list) {
	completionList->deleteChildren();
	completionList->visible = true;
	completionList->resetScroll();
	for (auto &item : list) {
		completionList->addItem(item.label);
	}

	this->completions = list;
}

void CodeEdit::setTriggerChars(std::vector<char> &chars) { this->triggerChars = chars; }

void CodeEdit::traverse(ts::Node &node, std::vector<size_t> &byteMap) {
	auto &rend = render->as<CodeEditRender>();

	ts::TreeCursor cursor(node);

	if (cursor.gotoFirstChild()) {
		do {
			auto current = cursor.currentNode();
			size_t startCodepoint = byteMap[current.startByte()];
			size_t endCodepoint = byteMap[current.endByte()];

			if (current.isNamed()) {
				if (current.childCount() == 0) {
					auto nodeColor = highlighter.getColor(current.type(), rend.textColor);

					for (int i = startCodepoint; i < endCodepoint; i++) {
						codepointColors[i] = nodeColor;
					}
				}

				traverse(current, byteMap);
			} else if (current.childCount() == 0) {
				auto nodeColor = highlighter.getColor(current.type(), rend.textColor);

				for (int i = startCodepoint; i < endCodepoint; i++) {
					codepointColors[i] = nodeColor;
				}
			}
		} while (cursor.gotoNextSibling());
	}
}

TSPoint CodeEdit::byteToTSPoint(size_t byte) {
	if (byte > text.size()) byte = text.size();
	if (lineStarts.empty()) return {0, static_cast<uint32_t>(byte)};

	auto rowIt = std::upper_bound(lineStarts.begin(), lineStarts.end(), byte);
	uint32_t row = rowIt == lineStarts.begin() ? 0 : std::distance(lineStarts.begin(), rowIt) - 1;
	uint32_t col = byte - lineStarts[row];

	return {row, col};
}

std::vector<size_t> CodeEdit::prepareByteMap() {
	std::vector<size_t> byteMap(text.size() + 1, 0);
	size_t codepointsCount = 0;

	for (size_t i = 0; i < text.size();) {
		byteMap[i] = codepointsCount;
		int codepointSize = 0;
		GetCodepointNext(text.c_str() + i, &codepointSize);
		for (size_t j = 1; j < codepointSize && (i + j) <= text.size(); j++) {
			byteMap[i + j] = codepointsCount;
		}
		i += codepointSize;
		codepointsCount++;
	}
	byteMap[text.size()] = codepointsCount;

	std::vector<size_t> lineStartCodepoints(lineStarts.size(), 0);
	for (size_t row = 0; row < lineStarts.size(); ++row) {
		size_t n = std::min(lineStarts[row], text.size());
		lineStartCodepoints[row] = byteMap[n];
	}

	this->lineStartCodepoints = lineStartCodepoints;

	return byteMap;
}

void CodeEdit::reparseWholeText() {
	int count = GetCodepointCount(text.c_str());
	codepointColors.assign(count, BLUE);

	tsTree.destroy();
	tsTree = tsParser.parseString(nullptr, text);

	auto node = tsTree.rootNode();
	auto byteMap = prepareByteMap();
	traverse(node, byteMap);
}

void CodeEdit::insertCompletion(int id) {
	auto charPos = calcCharPos(cursorPos.row, cursorPos.column);
	charPos--;

	size_t oldPos = charPos;
	size_t curr = charPos;
	do {
		auto &charAt = text.at(curr);
		if (charAt == ' ') {
			oldPos = curr + 1;
			break;
		}
		if (std::find(triggerChars.begin(), triggerChars.end(), charAt) != triggerChars.end()) {
			oldPos = curr + 1;
			break;
		}
		if (curr == 0) {
			oldPos = curr;
			break;
		}
		curr--;
	} while (curr >= 0 && curr <= text.size());
	replaceText(oldPos, charPos + 1, completions[id].textEdit.replacement);
}

void CodeEdit::drawText(Vector2 textBegin) {
	auto &rend = render->as<TextEditRender>();

	if (lineStarts.empty()) return;

	Vector2 old = textBegin;
	if (lineNumbers) {
		textBegin.x += std::floor(lineNumWidth * 1.5f) + rend.padding;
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

		int startPoint = lineStartCodepoints[row];
		int endPoint = (lineStartCodepoints.size() > (row + 1)) ? lineStartCodepoints[row + 1] : text.size();

		Vector2 linePos = {textBegin.x, textBegin.y + (row * lineHeight)};
		std::string lineStr(text.data() + startByte, endByte - startByte);

		auto vecIt = codepointColors.begin() + startPoint;
		DrawTextCode(*rend.font, lineStr.c_str(), linePos, totalFontSize, spacing, vecIt);
	}

	// diagnostics
	if (diagnosticsVec == nullptr) return;
	if (diagnosticsVec->count(diagnosticUri) == 0) return;

	for (auto &item : diagnosticsVec->at(diagnosticUri)) {
		if (item.range.start.line >= firstLine && item.range.start.line <= lastLine) {
			auto inRange = item.range;

			PosRange posRange;
			posRange.start.row = inRange.start.line;
			posRange.start.column = inRange.start.character;
			posRange.end.row = inRange.end.line;
			posRange.end.column = inRange.end.character;

			Color color = ORANGE;
			switch (item.severity) {
				case DIAGNOSTIC_ERROR:
					color = RED;
					break;
				case DIAGNOSTIC_WARNING:
					color = ORANGE;
					break;
				case DIAGNOSTIC_INFO:
					color = GRAY;
					break;
				case DIAGNOSTIC_HINT:
					color = GRAY;
					break;
			}

			auto rect = drawPosRangeUnderline(posRange, Fade(color, 0.8f));

			if (CheckCollisionPointRec(GetMousePosition(), rect)) {
				if (this->tooltip.expired()) {
					Vector2 mousePos = GetMousePosition();
					auto tooltip = std::make_shared<Tooltip>();
					tooltip->rect = rect;
					tooltip->setText(item.message);

					int yPos = rect.y + lineHeight;
					if (Gui::instance->hasMenuBar) {
						yPos -= lineHeight;
					}

					tooltip->setPosition({0, static_cast<int>(rect.x)}, {0, yPos});
					this->tooltip = tooltip;
					this->lastTooltipRect = rect;
					Gui::instance->add(tooltip, layerId + 1);
				}
			}
		}
	}

	// hovered item
	if (hoverInfoShown && (hoverInfoRange.start.row >= firstLine && hoverInfoRange.start.row <= lastLine)) {
		drawPosRange(hoverInfoRange, Fade(BLUE, 0.3f));
	}

	// completion list
	if (completionList->visible) {
		int startByte = lineStarts[cursorPos.row];
		int endByte = charPos;
		std::string lineStr(text.data() + startByte, endByte - startByte);

		auto measure = MeasureTextEx(*rend.font, lineStr.c_str(), totalFontSize, spacing);
		Vector2 listPos = {textBegin.x + measure.x, textBegin.y + ((cursorPos.row + 2) * lineHeight)};
		if (Gui::instance->hasMenuBar) {
			listPos.y -= lineHeight;
		}

		completionList->setPosition({0, static_cast<int>(listPos.x)}, {0, static_cast<int>(listPos.y)});
		completionList->draw();
	}
}

void CodeEdit::handleArrowKeys(KeyboardKey key) {
	if (completionList->visible) {
		switch (key) {
			case KEY_LEFT:
			case KEY_RIGHT: {
				if (completionList->visible) {
					completionList->visible = false;
				}
				TextEdit::handleArrowKeys(key);
			} break;
			case KEY_UP: {
				completionList->setCurrentToPrevious();
			} break;
			case KEY_DOWN: {
				completionList->setCurrentToNext();
			} break;
			default:
				break;
		}
	} else {
		TextEdit::handleArrowKeys(key);
	}
}

void CodeEdit::handleEnterTab(KeyboardKey key, KeyModifier mod) {
	if (completionList->visible) {
		if (key == KEY_ENTER || key == KEY_TAB) {
			int id = completionList->getCurrentId();
			insertCompletion(id);
			completionList->visible = false;
		}
	} else {
		TextEdit::handleEnterTab(key, mod);
	}
}
