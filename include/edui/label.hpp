#ifndef _EDUI_LABEL_H
#define _EDUI_LABEL_H

#include <memory>
#include <string>

#include "edui/tooltip.hpp"
#include "edui/widget.hpp"

namespace edui {
enum class HorizontalAlignment { TEXT_LEFT, TEXT_MIDDLE, TEXT_RIGHT };

enum class VerticalAlignment { TEXT_TOP, TEXT_CENTER, TEXT_BOTTOM };

struct LabelRender : public WidgetRender {
	HorizontalAlignment horiAlign = HorizontalAlignment::TEXT_LEFT;
	VerticalAlignment vertAlign = VerticalAlignment::TEXT_TOP;
	float fontSize = -1;
	Color textColor = BLACK;
	float spacing = -1;
	float fontYOffset = 0.0f;

	void applyTheme(const mINI::INIStructure &struc) {
		WidgetRender::applyTheme(struc);

		INISection section = struc.get("Label");
		textColor = parseColorString(section.get("TextColor"));
	};
};

/* The Label widget displays text inside it. */
struct Label : public Widget {
	std::shared_ptr<Tooltip> tooltip = nullptr;

	bool overflown = false;
	bool tooltipOnOverflow = true;

	Label();
	void translate() override;

	void draw() override;

	void setText(const std::string &text);
	std::string getText();
	virtual void resizeToFit();

	void mouseEntered() override;
	void mouseLeft() override;

protected:
	std::string shownText = "Hello!";
	std::string text = "Hello!";
	virtual void drawText();
};
}  // namespace edui

#endif
