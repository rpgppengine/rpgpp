#include "widgets/worldView/roomCanvas.hpp"

#include "basicTypes.hpp"
#include "edui/gui.hpp"
#include "raylib.h"
#include "room.hpp"
#include "widgets/roomToolbar.hpp"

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

			if (!brushMode) {
				onTileClicked.invoke(tileAtMouse);
			}
		}

		if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
			if (brushMode) {
				IVector tileAtMouse = grid.getTileAtPosition(getMouseWorldPos());
				if (brushTiles.count(tileAtMouse) == 0) {
					onBrush.invoke(tileAtMouse);
				}
				brushTiles.emplace(tileAtMouse);
			}
		}

		if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
			if (brushMode) {
				onBrushFinished.invoke(brushTiles);
			}
			brushTiles.clear();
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

	// layers
	int i = 0;
	for (auto &layer : room->getRoomLayers()) {
		RoomLayerId current = static_cast<RoomLayerId>(i);
		float alpha = current == layerId ? 1 : 0.25f;
		layer->draw(alpha);

		i++;
	}

	// start tile
	IVector startTile = room->getStartTile();
	auto startTileRect = room->getWorldTileRect(startTile);
	DrawRectangleLinesEx(startTileRect, 4.0f, GREEN);

	// mouse tile
	auto mouseTile = grid.getTileAtPosition(getMouseWorldPos());
	drawToolAtMouse(mouseTile, room->getWorldTileRect(mouseTile));
	auto rect = grid.getTileRect(mouseTile);
	DrawRectangleLinesEx(rect, 2.0f, Fade(DARKGRAY, 0.5f));

	// grid
	grid.draw();

	// selection mode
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

void RoomCanvas::setBrushMode(bool val) { brushMode = val; }

void RoomCanvas::drawToolAtMouse(IVector mouseTile, Rectangle tileRect) {
	switch (tool) {
		case TOOL_HAND:
			break;
		case TOOL_PLACE: {
			if (auto sharedPages = pagesWidget.lock()) {
				sharedPages->getCurrentPage()->drawVar(mouseTile);
			}
		} break;
		case TOOL_ERASE: {
			DrawRectangleRec(tileRect, Fade(MAROON, 0.75f));
		} break;
		case TOOL_EDIT:
			break;
		case TOOL_START: {
			DrawRectangleLinesEx(tileRect, 4.0f, Fade(GREEN, 0.75f));
		} break;
	}
}
