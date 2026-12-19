#ifndef _EDITOR_WIDGETS_LAYERPANELS_TILESLAYERPANEL_H
#define _EDITOR_WIDGETS_LAYERPANELS_TILESLAYERPANEL_H

#include <memory>

#include "tileset.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/worldView/tileSetCanvas.hpp"
namespace editor {
struct TilesLayerPanel : public RoomLayerPanel {
	TilesLayerPanel();
	void init(TileSet &tileSet);

	RoomLayerObjVariant getVariant() override;

protected:
	void place() override;
	void edit() override;

private:
	std::shared_ptr<TileSetCanvas> tileSetCanvas;
	TileBin bin;
};
}  // namespace editor

#endif
