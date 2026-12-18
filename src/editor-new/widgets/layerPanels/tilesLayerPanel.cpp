#include "widgets/layerPanels/tilesLayerPanel.hpp"

#include <memory>

#include "widgets/worldView/tileSetCanvas.hpp"

using namespace editor;

TilesLayerPanel::TilesLayerPanel() {
	tileSetCanvas = std::make_shared<TileSetCanvas>();
	tileSetCanvas->setSize({1, 0}, {1, 0});
	layout->add(tileSetCanvas);
}

void TilesLayerPanel::init(TileSet &tileSet) { tileSetCanvas->init(tileSet); }
