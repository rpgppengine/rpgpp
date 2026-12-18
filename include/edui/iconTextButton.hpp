#ifndef _EDUI_ICONTEXTBUTTON_H
#define _EDUI_ICONTEXTBUTTON_H

#include <cstddef>
#include <memory>
#include <string>

#include "edui/label.hpp"
#include "edui/widget.hpp"
#include "tooltip.hpp"

namespace edui {
struct IconTextButtonRender : public LabelRender {};

/* A button which displays an icon and text. */
struct IconTextButton : public Label {
	IconTextButton();
	void translate() override;

	int iconId = 0;
	int iconRectSize = 22;

	int tabId = 0;

	void draw() override;
	void calcRect(Rectangle &base) override;
	Rectangle getContentRect() override;

	void mouseEntered() override;
	void mouseLeft() override;

	void resizeToFit() override;

	Widget::Ptr clone() override;

	void setTooltip();
	void setTooltipText(const std::string &text, const std::string &translation = "");

protected:
	void drawContent();

	bool hasTooltip = false;
	std::string tooltipText;
	Str256 tooltipTranslationId;
	std::shared_ptr<Tooltip> tooltip = nullptr;
};
}  // namespace edui

#endif
