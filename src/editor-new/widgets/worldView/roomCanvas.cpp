#include "widgets/worldView/roomCanvas.hpp"

#include "basicTypes.hpp"

using namespace editor;

RoomCanvas::RoomCanvas() {}

void RoomCanvas::update() {
	edui::Canvas::update();

	if (room == nullptr) return;

	for (auto &layer : room->getRoomLayers()) {
		layer->update();
	}

	edui::Canvas::update();

	if (mouseIsInRect()) {
		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
			IVector tileAtMouse = grid.getTileAtPosition(getMouseWorldPos());

			if (selectionMode) {
				selectedTile = tileAtMouse;
			}

			onTileClicked.invoke(tileAtMouse);
		}
	}
}

void RoomCanvas::drawOverlay() {
	auto vec = grid.getTileAtPosition(getMouseWorldPos());
	if (vec.valid()) {
		auto format = TextFormat("[%i, %i]", vec.x, vec.y);
		DrawText(format, 4, 4, 36, DARKGRAY);
	}
}

void RoomCanvas::drawCanvas() {
	if (room == nullptr) return;

	for (auto &layer : room->getRoomLayers()) {
		layer->draw();
	}

	auto mouseTile = grid.getTileAtPosition(getMouseWorldPos());
	if (mouseTile.valid()) {
		auto rect = grid.getTileRect(mouseTile);
		DrawRectangleLinesEx(rect, 2.0f, Fade(DARKGRAY, 0.5f));
	}

	grid.draw();

	if (selectionMode) {
		if (selectedTile.valid()) {
			auto rect = grid.getTileRect(selectedTile);
			DrawRectangleRec(rect, Fade(DARKBLUE, 0.25f));
		}
	}
}

void RoomCanvas::setRoom(Room *room) {
	this->room = room;
	grid.tileWidth = room->getWorldTileSize();
	grid.tileHeight = room->getWorldTileSize();
	grid.rows = room->getWorldHeight();
	grid.columns = room->getWorldWidth();
}

void RoomCanvas::setSelectionMode(bool val) { selectionMode = val; }

IVector RoomCanvas::getSelectedTile() { return selectedTile; }
