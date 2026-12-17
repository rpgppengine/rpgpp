#ifndef _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H
#define _EDITOR_WIDGETS_WORLDVIEW_ROOMCANVAS_H

#include "edui/canvas.hpp"
#include "room.hpp"
#include "utils/gridDraw.hpp"
namespace editor {
struct RoomCanvas : public edui::Canvas {
	RoomCanvas();

	void update() override;
	void drawOverlay() override;
	void drawCanvas() override;

	void setRoom(Room *room);

private:
	Room *room = nullptr;
	GridDraw grid;
};
}  // namespace editor

#endif
