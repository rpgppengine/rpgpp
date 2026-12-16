#include "collisionsLayer.hpp"

#include "game.hpp"
#include "raylib.h"

CollisionsLayer::CollisionsLayer() {}

void CollisionsLayer::draw(float alpha) {
	bool debugDraw = this->debugDraw;
	if (Game::instancePtr() != nullptr) {
		if (Game::getBin().gameSet.debugDraw) {
			debugDraw = true;
		}
	}

	if (debugDraw) {
		for (auto &[key, val] : map) {
			auto rect = getTileRect(key);
			DrawRectangleRec(rect, Fade(MAROON, 0.3f));
		}
	}
}

void CollisionsLayer::setWithArgument(IVector key, ElementProperty arg) { placeCollision(key); }

void CollisionsLayer::placeCollision(IVector pos) {
	bool val = true;
	setAt(pos, val);
}
