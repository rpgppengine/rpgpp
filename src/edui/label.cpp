#include "edui/label.hpp"

#include <cmath>
#include <cstdio>
#include <memory>

#include "edui/gui.hpp"
#include "edui/helper.hpp"
#include "edui/tooltip.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "raymath.h"

using namespace edui;

Label::Label() {
	render = std::make_unique<LabelRender>();
	render->padding = 2;
	render->focusBgColor = RAYWHITE;
	render->as<LabelRender>().vertAlign = VerticalAlignment::TEXT_CENTER;
}

void Label::translate() { setText(getTranslation(translationId.c_str(), text)); }

void Label::draw() {
	auto &rend = render->as<LabelRender>();

	DrawRectangleRec(rect, rend.bgColor);
	DrawRectangleLinesEx(rect, rend.border, rend.currentBorderColor);

	drawText();
}

void Label::drawText() {
	auto &rend = render->as<LabelRender>();

	if (rend.font == nullptr) return;
	if (text.empty()) return;

	auto paddingRect = getPaddingRect();

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	Vector2 textSize = MeasureTextEx(*rend.font, shownText.c_str(), totalFontSize, spacing);

	setText(this->text);

	Vector2 textPos;
	textPos.x = paddingRect.x + Lerp(0.0f, paddingRect.width - textSize.x, (static_cast<float>(rend.horiAlign) * 0.5f));
	textPos.y =
		paddingRect.y + Lerp(0.0f, paddingRect.height - textSize.y, (static_cast<float>(rend.vertAlign) * 0.5f));
	textPos.y += rend.fontYOffset;

	textPos.x = std::floor(textPos.x);
	textPos.y = std::floor(textPos.y);

	DrawTextEx(*rend.font, shownText.c_str(), textPos, totalFontSize, spacing, rend.textColor);
}

void Label::setText(const std::string &text) {
	this->text = text;

	auto &rend = render->as<LabelRender>();
	if (rend.font == nullptr) return;

	auto paddingRect = getPaddingRect();

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	overflown = drawOverflownText(paddingRect, rend.font, totalFontSize, spacing, text, &shownText);
}

std::string Label::getText() { return text; }

void Label::resizeToFit() {
	auto &rend = render->as<LabelRender>();
	if (rend.font == nullptr) return;

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	Vector2 measure = MeasureTextEx(*rend.font, text.c_str(), totalFontSize, spacing);

	layout.width.scale = 0;
	layout.width.offset = measure.x + (rend.padding * 2);
}

void Label::mouseEntered() {
	if (overflown && tooltipOnOverflow) {
		if (!text.empty()) {
			this->tooltip = std::make_shared<Tooltip>();
			tooltip->setText(text);
			tooltip->setPosition({0, static_cast<int>(GetMousePosition().x)},
								 {0, static_cast<int>(GetMousePosition().y)});
			Gui::instance->add(tooltip, layerId + 1);
		}
	}
	Widget::mouseEntered();
}

void Label::mouseLeft() {
	if (this->tooltip != nullptr) {
		this->tooltip->markDelete();
	}
	Widget::mouseLeft();
}
