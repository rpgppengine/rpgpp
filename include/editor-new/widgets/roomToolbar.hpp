#ifndef _EDITOR_WIDGETS_ROOMTOOLBAR_H
#define _EDITOR_WIDGETS_ROOMTOOLBAR_H

#include <array>

#include "edui/horizontalContainer.hpp"
#include "edui/signal.hpp"
namespace editor {
enum RoomTool { TOOL_HAND, TOOL_PLACE, TOOL_ERASE, TOOL_EDIT };

const int ROOMTOOL_COUNT = 4;

struct RoomToolEntry {
	int iconId;
	std::string title;
};

struct RoomToolbar : public edui::HorizontalContainer {
	edui::SignalT<RoomTool> onToolChanged;
	edui::SignalT<bool> onBrushToggled;

	RoomToolbar();
	RoomTool getCurrentTool();

private:
	std::array<RoomToolEntry, ROOMTOOL_COUNT> makeEntries();
	RoomTool currentTool = TOOL_HAND;
};
}  // namespace editor

#endif
