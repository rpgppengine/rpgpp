#include "widgets/layerPanels/collisionsLayerPanel.hpp"

#include "collisionsLayer.hpp"
#include "raylib.h"
#include "room.hpp"

using namespace editor;

CollisionsLayerPanel::CollisionsLayerPanel() {}

void CollisionsLayerPanel::drawVar(IVector pos) {
	if (room == nullptr) return;

	auto &layer = room->getLayer(ROOM_COLLISIONS).as<CollisionsLayer>();
	layer.drawTile(pos);
}
