#include "widgets/layerPanels/tilesLayerPanel.hpp"

#include <memory>

#include "basicTypes.hpp"
#include "raylib.h"
#include "room.hpp"
#include "roomtypes.hpp"
#include "tilesLayer.hpp"
#include "widgets/roomLayerPages.hpp"
#include "widgets/worldView/tileSetCanvas.hpp"

using namespace editor;

TilesLayerPanel::TilesLayerPanel() {
	tileSetCanvas = std::make_shared<TileSetCanvas>();
	tileSetCanvas->setSize({1, 0}, {1, 0});
	layout->add(tileSetCanvas);

	tileSetCanvas->enableSelection();

	IVector first{0, 0};
	tileSetCanvas->setSelectedTile(first);

	tileSetCanvas->onTileSelected.connect([this](IVector atlasTile) {
		bin.atlasPos = atlasTile;
		onSubmit.invoke(bin);
	});
}

RoomLayerObjVariant TilesLayerPanel::getVariant() { return bin; }

void TilesLayerPanel::setVariant(const RoomLayerObjVariant &var, bool filled) {
	auto bin = std::get<TileBin>(var);
	tileSetCanvas->setSelectedTile(bin.atlasPos);
	this->bin = bin;
}

void TilesLayerPanel::drawVar(IVector pos) {
	if (room == nullptr) return;

	auto &layer = room->getLayer(ROOM_TILES).as<TilesLayer>();
	layer.drawTileAt(pos, bin.atlasPos, PAGE_PLACE_ALPHA);
}

void TilesLayerPanel::init(TileSet &tileSet) { tileSetCanvas->init(tileSet); }

void TilesLayerPanel::place() { tileSetCanvas->visible = true; }

void TilesLayerPanel::edit() { tileSetCanvas->visible = true; }
