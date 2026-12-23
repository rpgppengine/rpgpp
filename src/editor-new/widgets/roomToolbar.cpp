#include "widgets/roomToolbar.hpp"

#include <array>
#include <cstddef>
#include <memory>

#include "edui/horizontalContainer.hpp"
#include "edui/toggleButton.hpp"
#include "edui/toggleGroup.hpp"
#include "edui/verticalContainer.hpp"
#include "icons.hpp"
#include "services/interface.hpp"

using namespace editor;

RoomToolbar::RoomToolbar() {
	render->padding = INTERFACE_SPACING;
	render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;
	currentTool = TOOL_HAND;

	auto arr = makeEntries();

	toolsGroup = std::make_shared<edui::ToggleGroup>();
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

	toolsGroup->onToggled.connect([this](size_t index) {
		onToolChanged.invoke(static_cast<RoomTool>(index));
		currentTool = static_cast<RoomTool>(index);
	});

	brushToggle = std::make_shared<edui::ToggleButton>();
	brushToggle->iconId = ICON_BRUSH_CLASSIC;
	brushToggle->translationId = "Room.Tools.Brush";
	brushToggle->setText("Brush");
	add(brushToggle);

	brushToggle->resizeToFit();
	brushToggle->onToggled.connect([this](bool val) { onBrushToggled.invoke(val); });
}

void RoomToolbar::unfocused() {
	edui::HorizontalContainer::unfocused();
	brushToggle->unfocused();
}

std::array<RoomToolEntry, ROOMTOOL_COUNT> RoomToolbar::makeEntries() {
	std::array<RoomToolEntry, ROOMTOOL_COUNT> arr;

	arr[TOOL_HAND] = {ICON_CURSOR_HAND, "Hand"};
	arr[TOOL_PLACE] = {ICON_PENCIL_BIG, "Place"};
	arr[TOOL_ERASE] = {ICON_RUBBER, "Erase"};
	arr[TOOL_EDIT] = {ICON_BURGER_MENU, "Edit"};
	arr[TOOL_START] = {ICON_TARGET, "StartTile"};

	return arr;
}

RoomTool RoomToolbar::getCurrentTool() { return currentTool; }

void RoomToolbar::setTool(RoomTool tool) {
	toolsGroup->toggleItem(static_cast<int>(tool));
	currentTool = tool;
}

bool RoomToolbar::getBrush() { return brushToggle->getActive(); }

void RoomToolbar::toggleBrush() { brushToggle->toggle(); }
