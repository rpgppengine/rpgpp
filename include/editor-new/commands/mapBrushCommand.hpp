#ifndef _EDITOR_COMMANDS_MAPBRUSHCOMMAND_H
#define _EDITOR_COMMANDS_MAPBRUSHCOMMAND_H

#include <set>
#include <vector>

#include "basicTypes.hpp"
#include "commands/mapModifyCommand.hpp"
#include "room.hpp"
#include "roomLayer.hpp"
#include "utils/command.hpp"
#include "widgets/roomToolbar.hpp"

namespace editor {
struct MapBrushCommand : public Command {
	Room *room;

	std::set<IVector> tiles;
	RoomTool tool;
	RoomLayerId layerId;
	RoomLayerObjVariant variant;

	std::map<IVector, RoomTileEntry> previous;

	void execute() override {
		auto &layer = room->getLayer(layerId);

		for (auto &tile : tiles) {
			// auto previousEntry = layer.getAtVar(tile);
			// previous[tile] = previousEntry;

			execMapModify(layer, tool, tile, variant);
		}
	}

	void undo() override {
		auto &layer = room->getLayer(layerId);
		for (auto &[key, entry] : previous) {
			layer.setAtVar(key, entry);
		}
		printf("undo (brush) \n");
	}
};
}  // namespace editor

#endif
