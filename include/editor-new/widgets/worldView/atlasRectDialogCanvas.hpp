#ifndef _EDITOR_WIDGETS_WORLDIVEW_ATLASRECTDIALOGCANVAS_H
#define _EDITOR_WIDGETS_WORLDIVEW_ATLASRECTDIALOGCANVAS_H

#include "edui/canvas.hpp"
#include "raylib.h"
#include "utils/boundingBox.hpp"
#include "utils/gridDraw.hpp"
namespace editor {
struct AtlasRectDialogCanvas : public edui::Canvas {
	AtlasRectDialogCanvas();

	void init(Texture &texture, Rectangle atlasRect);

	void update() override;
	void drawOverlay() override;
	void drawCanvas() override;

	editor::BoundingBox &getBoundingBox();

private:
	Texture texture;
	GridDraw grid;
	editor::BoundingBox box;
};
}  // namespace editor

#endif
