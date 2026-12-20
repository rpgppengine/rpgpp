#ifndef _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H
#define _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H

#include <memory>
#include <set>

#include "basicTypes.hpp"
#include "edui/canvas.hpp"
#include "edui/signal.hpp"
#include "room.hpp"
#include "utils/gridDraw.hpp"
#include "widgets/roomLayerPages.hpp"
#include "widgets/roomToolbar.hpp"
namespace editor {
struct RoomCanvas : public edui::Canvas {
	edui::SignalT<IVector> onTileClicked;
	edui::SignalT<IVector> onBrush;
	edui::SignalT<std::set<IVector>> onBrushFinished;

	std::weak_ptr<RoomLayerPages> pagesWidget;

	RoomTool tool;
	RoomLayerId layerId;

	RoomCanvas();

	void update() override;
	void drawOverlay() override;
	void drawCanvas() override;

	void setRoom(Room *room);

	void setSelectionMode(bool val);
	IVector getSelectedTile();

	void setBrushMode(bool val);

private:
	Room *room = nullptr;
	GridDraw grid;

	bool selectionMode = false;
	IVector selectedTile = {0, 0};

	bool brushMode = false;
	std::set<IVector> brushTiles = {};

	void drawToolAtMouse(IVector mouseTile, Rectangle tileRect);
};
}  // namespace editor

#endif
