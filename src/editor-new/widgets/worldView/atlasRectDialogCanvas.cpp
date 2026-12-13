#include "widgets/worldView/atlasRectDialogCanvas.hpp"

#include "drawHelper.hpp"
#include "edui/canvas.hpp"
#include "edui/confirmDialog.hpp"
#include "raylib.h"
#include "utils/boundingBox.hpp"

using namespace editor;

AtlasRectDialogCanvas::AtlasRectDialogCanvas() {
	camera.zoom = 16.0f;
	cameraMaxZoom = camera.zoom;
	grid.color = Fade(DARKGRAY, 0.5f);

	grid.tileWidth = 1;
	grid.tileHeight = 1;

	box.setPadding(1);
	box.setBaseColor(BLUE);
}

void AtlasRectDialogCanvas::init(Texture &texture, Rectangle atlasRect) {
	this->texture = texture;
	box.setRectangle(atlasRect);

	Rectangle textureRect = {0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
	grid.columns = textureRect.width;
	grid.rows = textureRect.height;
}

void AtlasRectDialogCanvas::update() {
	edui::Canvas::update();
	if (IsTextureValid(texture)) {
		box.setMousePos(mouseWorldPos);
		box.update();
	}
}

void AtlasRectDialogCanvas::drawOverlay() {
	Rectangle atlasRect = box.getRectangle();

	auto format = TextFormat("[%i, %i, %i, %i]", static_cast<int>(atlasRect.x), static_cast<int>(atlasRect.y),
							 static_cast<int>(atlasRect.width), static_cast<int>(atlasRect.height));
	DrawText(format, 4, 4, 36, DARKGRAY);
}

void AtlasRectDialogCanvas::drawCanvas() {
	Rectangle textureRect = {0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
	DrawTexture(texture, 0, 0, WHITE);

	grid.draw();
	DrawRectangleLinesPro(textureRect, DARKGRAY);

	box.draw();
}

editor::BoundingBox &AtlasRectDialogCanvas::getBoundingBox() { return box; }
