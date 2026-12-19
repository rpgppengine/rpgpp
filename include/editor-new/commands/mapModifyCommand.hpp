#ifndef _EDITOR_COMMAND_MAPMODIFYCOMMAND_H
#define _EDITOR_COMMAND_MAPMODIFYCOMMAND_H

#include "basicTypes.hpp"
#include "room.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "utils/command.hpp"
#include "widgets/roomToolbar.hpp"

namespace editor {
inline void execMapModify(RoomLayer &layer, RoomTool tool, IVector worldPos, RoomLayerObjVariant &variant) {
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

struct MapModifyCommand : public Command {
	Room *room;

	IVector worldPos;
	RoomTool tool;
	RoomLayerId layerId;
	RoomLayerObjVariant variant;

	RoomTileEntry previous;
	IVector previousStart;

	void execute() override {
		auto &layer = room->getLayer(layerId);
		previous = layer.getAtVar(worldPos);
		previousStart = room->getStartTile();

		if (tool == TOOL_START) {
			room->setStartTile(worldPos.toFloat());
		} else {
			execMapModify(layer, tool, worldPos, variant);
		}
	}

	void undo() override {
		auto &layer = room->getLayer(layerId);

		if (tool == TOOL_START) {
			room->setStartTile(previousStart.toFloat());
		} else {
			layer.setAtVar(worldPos, previous);
		}
	}
};

}  // namespace editor

#endif
