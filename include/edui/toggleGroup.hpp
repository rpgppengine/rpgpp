#ifndef _EDUI_TOGGLEGROUP_H
#define _EDUI_TOGGLEGROUP_H

#include <cstddef>
#include <memory>
#include <string>

#include "edui/horizontalContainer.hpp"
#include "edui/widget.hpp"
#include "signal.hpp"

namespace edui {
struct ToggleGroupRender : public HorizontalContainerRender {};

/* A group of toggle buttons. Only one is active at a time. */
struct ToggleGroup : public HorizontalContainer {
	edui::SignalT<size_t> onToggled;

	ToggleGroup();
	void applyTheme(const mINI::INIStructure &struc) override;

	void addItem(const std::string &text, int iconId, const std::string &tooltip = "");

	void toggleItem(int index);
	void setWidthFit();

private:
	std::weak_ptr<edui::Widget> activeItem;
};
}  // namespace edui

#endif
