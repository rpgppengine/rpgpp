#ifndef _EDITOR_WIDGETS_ROOMTOOLBAR_H
#define _EDITOR_WIDGETS_ROOMTOOLBAR_H

#include <array>

#include "edui/horizontalContainer.hpp"
namespace editor {
enum RoomTool { TOOL_HAND, TOOL_PLACE, TOOL_ERASE };

const int ROOMTOOL_COUNT = 3;

struct RoomToolEntry {
	int iconId;
	std::string title;
};

struct RoomToolbar : public edui::HorizontalContainer {
	RoomToolbar();

private:
	std::array<RoomToolEntry, ROOMTOOL_COUNT> makeEntries();
};
}  // namespace editor

#endif
