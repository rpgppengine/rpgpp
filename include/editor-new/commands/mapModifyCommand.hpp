#ifndef _EDITOR_COMMAND_MAPMODIFYCOMMAND_H
#define _EDITOR_COMMAND_MAPMODIFYCOMMAND_H

#include "basicTypes.hpp"
#include "room.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "utils/command.hpp"
#include "widgets/roomToolbar.hpp"
namespace editor {
struct MapModifyCommand : public Command {
	Room *room;

	IVector worldPos;
	RoomTool tool;
	RoomLayerId layerId;
	RoomLayerObjVariant variant;

	RoomTileEntry previous;

	void execute() override {
		auto &layer = room->getLayer(layerId);
		previous = layer.getAtVar(worldPos);

		// execute based on tool..
		switch (tool) {
			case TOOL_HAND:
				break;
			case TOOL_PLACE:
				layer.setAtVar(worldPos, {true, variant});
				break;
			case TOOL_ERASE:
				layer.removeAt(worldPos);
				break;
			case TOOL_EDIT:
				layer.setAtVar(worldPos, {true, variant});
				break;
			default:
				break;
		}
	}

	void undo() override {
		auto &layer = room->getLayer(layerId);
		layer.setAtVar(worldPos, previous);
	}
};
}  // namespace editor

#endif
