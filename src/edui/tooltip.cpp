#include "edui/tooltip.hpp"

#include <memory>
#include <string>

#include "edui/gui.hpp"
#include "raylib.h"
#include "widget.hpp"

using namespace edui;

Tooltip::Tooltip() {
	render = std::make_unique<TooltipRender>();
	render->padding = 2;
}

void Tooltip::onAdded() { Widget::onAdded(); }

void Tooltip::draw() {
	auto &rend = render->as<TooltipRender>();

	DrawRectangleRec(rect, rend.currentBgColor);
	DrawRectangleLinesEx(rect, rend.border, rend.currentBorderColor);

	if (rend.font == nullptr) return;

	auto paddingRect = getPaddingRect();

	setText(this->text);

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;
	Vector2 textPos = {paddingRect.x, paddingRect.y};
	DrawTextEx(*rend.font, text.c_str(), textPos, totalFontSize, spacing, rend.textColor);
}

void Tooltip::setText(const std::string &text) {
	this->text = text;

	auto &rend = render->as<TooltipRender>();

	if (rend.font == nullptr) return;

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;
	Vector2 textSize = MeasureTextEx(*rend.font, text.c_str(), totalFontSize, spacing);

	layout.width.offset = textSize.x + (rend.padding * 2);
	layout.height.offset = textSize.y + (rend.padding * 2);

	Vector2 screenSize = {static_cast<float>(GetRenderWidth()), static_cast<float>(GetRenderHeight())};

	if ((layout.x.offset + layout.width.offset) > screenSize.x) {
		int difference = (layout.x.offset + layout.width.offset) - screenSize.x;
		layout.x.offset -= difference;
	}

	if ((layout.y.offset + layout.height.offset) > screenSize.y) {
		int difference = (layout.y.offset + layout.height.offset) - screenSize.y;
		layout.y.offset -= difference;
	}
}
