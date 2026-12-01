#ifndef _EDUI_VERTICALCONTAINER_H
#define _EDUI_VERTICALCONTAINER_H

#include <memory>

#include "edui/scrollableContainer.hpp"
#include "edui/verticalScrollbar.hpp"
#include "edui/widget.hpp"

namespace edui {
struct VerticalContainerRender : public ScrollableContainerRender {
	int space = 0;
};

/* A container which positions its children in a vertical layout. */
struct VerticalContainer : public ScrollableContainer {
	typedef std::shared_ptr<VerticalContainer> Ptr;

	std::shared_ptr<edui::VerticalScrollbar> scrollbar;

	bool overflown = false;
	Rectangle scrollbarRect = {0, 0, 0, 0};
	bool scrolling = false;
	Vector2 scrollOffset = {0, 0};

	VerticalContainer();
	void applyTheme(const mINI::INIStructure &struc) override;

	void update() override;
	void draw() override;

	void add(std::shared_ptr<Widget> widget, int layerId = 0) override;

	void scrolled(float mouseWheel) override;

	void updateContentRect() override;
	void updateWidgets();
	void fixScroll();

	Widget::Ptr clone() override { return std::make_shared<VerticalContainer>(*this); }
};
};	// namespace edui

#endif
