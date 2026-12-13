#ifndef _EDITOR_WIDGETS_WORLDVIEW_PROPCANVAS_H
#define _EDITOR_WIDGETS_WORLDVIEW_PROPCANVAS_H

#include "edui/canvas.hpp"
#include "prop.hpp"
#include "utils/boundingBox.hpp"
#include "utils/gridDraw.hpp"
namespace editor {
struct PropCanvas : public edui::Canvas {
	edui::SignalT2<Rectangle, Rectangle> onCollisionChanged;

	PropCanvas();

	void init(Prop *prop);
	void refresh();

	void update() override;
	void drawCanvas() override;

private:
	Prop *prop = nullptr;
	GridDraw grid;
	editor::BoundingBox box;
};
}  // namespace editor

#endif
