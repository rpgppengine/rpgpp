#include "widgets/roomToolbar.hpp"

#include <array>
#include <memory>

#include "edui/toggleGroup.hpp"
#include "edui/verticalContainer.hpp"
#include "icons.hpp"
#include "services/interface.hpp"

using namespace editor;

RoomToolbar::RoomToolbar() {
	render->padding = INTERFACE_SPACING;
	render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;

	auto arr = makeEntries();

	auto toolsGroup = std::make_shared<edui::ToggleGroup>();
	toolsGroup->translationId = "Room.Tools";
	toolsGroup->render->border = 0;
	toolsGroup->render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;
	toolsGroup->setSize({0, 0}, {1, 0});

	for (auto &entry : arr) {
		toolsGroup->addItem("", entry.iconId, entry.title);
	}

	toolsGroup->toggleItem(0);
	toolsGroup->setWidthFit();
	add(toolsGroup);
}

std::array<RoomToolEntry, ROOMTOOL_COUNT> RoomToolbar::makeEntries() {
	std::array<RoomToolEntry, ROOMTOOL_COUNT> arr;

	arr[TOOL_HAND] = {ICON_CURSOR_HAND, "Hand"};
	arr[TOOL_PLACE] = {ICON_PENCIL_BIG, "Place"};
	arr[TOOL_ERASE] = {ICON_RUBBER, "Erase"};

	return arr;
}
