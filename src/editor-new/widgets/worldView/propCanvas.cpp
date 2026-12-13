#include "widgets/worldView/propCanvas.hpp"

#include "drawHelper.hpp"
#include "edui/canvas.hpp"
#include "raylib.h"

using namespace editor;

PropCanvas::PropCanvas() {
	camera.zoom = 7.5f;
	cameraMaxZoom = camera.zoom;

	grid.color = Fade(DARKGRAY, 0.25f);
	grid.tileWidth = RPGPP_DRAW_MULTIPLIER;
	grid.tileHeight = RPGPP_DRAW_MULTIPLIER;

	box.setSnap(RPGPP_DRAW_MULTIPLIER);

	box.mouseReleased.connect(
		[this](Rectangle oldRect, Rectangle newRect) { this->onCollisionChanged.invoke(oldRect, newRect); });
}

void PropCanvas::update() {
	edui::Canvas::update();

	if (prop != nullptr) {
		box.setMousePos(mouseWorldPos);
		box.update();
	}
}

void PropCanvas::drawCanvas() {
	if (prop == nullptr) return;

	prop->draw();
	grid.draw();
	box.draw();

	DrawRectangleLinesPro(prop->getRect(), DARKGRAY);
}

void PropCanvas::init(Prop *prop) {
	this->prop = prop;
	refresh();
}

void PropCanvas::refresh() {
	if (prop == nullptr) return;

	grid.columns = prop->getRect().width / RPGPP_DRAW_MULTIPLIER;
	grid.rows = prop->getRect().height / RPGPP_DRAW_MULTIPLIER;
	box.setRectangle(prop->getWorldCollisionRect());
}
