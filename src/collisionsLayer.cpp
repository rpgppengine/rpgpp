#include "collisionsLayer.hpp"

#include "game.hpp"
#include "raylib.h"
#include "roomLayer.hpp"

CollisionsLayer::CollisionsLayer() {}

void CollisionsLayer::draw(float alpha) {
	this->alpha = alpha < 0.8f ? alpha : 0.8f;
	bool debugDraw = this->debugDraw;
	if (Game::instancePtr() != nullptr) {
		if (Game::getBin().gameSet.debugDraw) {
			debugDraw = true;
		}
	}

	if (debugDraw) {
		for (auto &[key, val] : map) {
			drawTile(key);
		}
	}
}

void CollisionsLayer::setWithArgument(IVector key, ElementProperty arg) { placeCollision(key); }

void CollisionsLayer::setAtVar(IVector pos, const RoomTileEntry &obj) {
	if (!obj.filled) {
		removeAt(pos);
	} else {
		placeCollision(pos);
	}
}

RoomTileEntry CollisionsLayer::getAtVar(IVector pos) {
	RoomTileEntry entry;
	entry.filled = exists(pos);
	if (entry.filled) {
		entry.obj = true;
	}
	return entry;
}

std::vector<RoomTileEntry> CollisionsLayer::getEntries() {
	std::vector<RoomTileEntry> vec;
	for (auto &[key, val] : map) {
		vec.push_back({true, val});
	}
	return vec;
}

void CollisionsLayer::drawTile(IVector pos) {
	auto rect = getTileRect(pos);
	DrawRectangleRec(rect, Fade(MAROON, alpha));
}

void CollisionsLayer::placeCollision(IVector pos) {
	bool val = true;
	setAt(pos, val);
}

void CollisionsLayer::loadBin(std::vector<IVector> &bin) {
	for (auto &tile : bin) {
		placeCollision(tile);
	}
}
