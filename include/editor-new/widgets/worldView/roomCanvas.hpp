#ifndef _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H
#define _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H

#include "basicTypes.hpp"
#include "edui/canvas.hpp"
#include "edui/signal.hpp"
#include "room.hpp"
#include "utils/gridDraw.hpp"
namespace editor {
struct RoomCanvas : public edui::Canvas {
	edui::SignalT<IVector> onTileClicked;

	RoomCanvas();

	void update() override;
	void drawOverlay() override;
	void drawCanvas() override;

	void setRoom(Room *room);
	void setSelectionMode(bool val);
	IVector getSelectedTile();

private:
	Room *room = nullptr;
	GridDraw grid;

	bool selectionMode = false;
	IVector selectedTile = {0, 0};
};
}  // namespace editor

#endif
