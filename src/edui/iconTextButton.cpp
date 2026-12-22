#include "edui/iconTextButton.hpp"

#include <memory>
#include <string>

#include "edui/gui.hpp"
#include "edui/label.hpp"
#include "edui/raygui_subset.hpp"
#include "edui/widget.hpp"
#include "helper.hpp"
#include "raylib.h"

using namespace edui;

IconTextButton::IconTextButton() {
	render = std::make_unique<IconTextButtonRender>();
	render->padding = 2;
	auto &rend = render->as<IconTextButtonRender>();
	rend.vertAlign = VerticalAlignment::TEXT_CENTER;
}

void IconTextButton::translate() {
	Label::translate();
	if (hasTooltip) {
		setTooltip();
	}
}

void IconTextButton::calcRect(Rectangle &base) { Label::calcRect(base); }

Rectangle IconTextButton::getContentRect() {
	if (iconId == 0) {
		return Label::getContentRect();
	} else {
		auto &rend = render->as<IconTextButtonRender>();
		return {rect.x + rect.height - rend.padding, rect.y, rect.width - EDUI_SECONDARY_HEIGHT, EDUI_SECONDARY_HEIGHT};
	}
}

void IconTextButton::mouseEntered() {
	if (hasTooltip) {
		if (!tooltipText.empty()) {
			tooltip = std::make_shared<Tooltip>();
			tooltip->setText(tooltipText);
			tooltip->setPosition({0, static_cast<int>(GetMousePosition().x)},
								 {0, static_cast<int>(GetMousePosition().y)});
			Gui::instance->add(tooltip, layerId + 1);
		}
	}
	Label::mouseEntered();
}

void IconTextButton::mouseLeft() {
	if (tooltip != nullptr) {
		tooltip->markDelete();
	}
	Label::mouseLeft();
}

void IconTextButton::draw() {
	auto &rend = render->as<IconTextButtonRender>();

	DrawRectangleRec(rect, rend.currentBgColor);
	DrawRectangleLinesEx(rect, rend.border, rend.currentBorderColor);

	drawContent();
}

void IconTextButton::drawContent() {
	auto &rend = render->as<IconTextButtonRender>();

	drawText();

	Rectangle iconRect = {rect.x, rect.y, RAYGUI_ICON_SIZE, RAYGUI_ICON_SIZE};
	Rectangle destIconRect = {rect.x, rect.y, EDUI_SECONDARY_HEIGHT, EDUI_SECONDARY_HEIGHT};
	rectCenter(destIconRect, &iconRect);

	GuiDrawIcon(iconId, static_cast<int>(iconRect.x), static_cast<int>(iconRect.y), 1, rend.currentBorderColor);
}

void IconTextButton::resizeToFit() {
	auto &rend = render->as<LabelRender>();

	float totalFontSize = rend.fontSize > 0 ? rend.fontSize : Gui::instance->labelFontSize;
	float spacing = rend.spacing > 0 ? rend.spacing : Gui::instance->fontSpacing;

	bool hasText = !text.empty();
	bool hasIcon = iconId > 0;
	float totalWidth = 0;

	if (hasText) {
		Vector2 textSize = MeasureTextEx(Gui::instance->font, text.c_str(), totalFontSize, spacing);
		totalWidth = textSize.x + (rend.padding * 2);

		if (hasIcon) {
			totalWidth += iconRectSize + (rend.padding * 2);
		}
	} else if (hasIcon) {
		totalWidth = iconRectSize + (rend.padding * 2);
	}

	layout.width.offset = totalWidth;
	layout.width.scale = 0;
}

Widget::Ptr IconTextButton::clone() { return std::make_shared<IconTextButton>(*this); }

void IconTextButton::setTooltip() {
	this->hasTooltip = true;
	this->tooltipText = getTranslation(tooltipTranslationId.c_str(), tooltipText);
}

void IconTextButton::setTooltipText(const std::string &text, const std::string &translation) {
	this->hasTooltip = true;
	this->tooltipText = text;
	this->tooltipTranslationId = translation;

	this->tooltipText = getTranslation(tooltipTranslationId.c_str(), tooltipText);
}
