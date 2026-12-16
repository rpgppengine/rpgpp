#include "propsLayer.hpp"

#include <string>
#include <variant>

#include "basicTypes.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "prop.hpp"
#include "raylib.h"
#include "roomLayer.hpp"

PropsLayer::PropsLayer() {}

void PropsLayer::drawBeforeY(float y, float alpha) {
	for (auto &[key, prop] : map) {
		if (prop.getCollisionCenter().y <= y) {
			prop.draw();
		}
	}
}

void PropsLayer::drawAfterY(float y, float alpha) {
	for (auto &[key, prop] : map) {
		if (prop.getCollisionCenter().y >= y) {
			prop.draw();
		}
	}
}

void PropsLayer::setAt(IVector key, Prop &val) {
	Vector2 worldPos = {static_cast<float>(key.x * worldTileSize), static_cast<float>(key.y * worldTileSize)};
	val.setWorldTilePos(worldPos, worldTileSize);
	RoomLayerT<Prop>::setAt(key, val);
}

void PropsLayer::setWithArgument(IVector key, ElementProperty arg) {
	if (std::holds_alternative<std::string>(arg)) {
		std::string source = std::get<std::string>(arg);
		placeProp(key, source);
	}
}

void PropsLayer::placeProp(IVector key, const std::string &source) {
	bool valid = false;
	Prop p;
	if (Game::instancePtr() != nullptr) {
		p = Game::getResources().getUnpacker().loadT<Prop>(source, valid);
		p.afterLoad();
	} else {
		std::filesystem::path fPath = (GetApplicationDirectory());
		fPath /= source;

		p = deserializeResource<Prop>(fPath, valid);
		p.loadFile();
	}

	if (valid) {
		setAt(key, p);
	}
}

void PropsLayer::afterLoad() {
	for (auto &[key, prop] : map) {
		prop.afterLoad();
	}
}

void PropsLayer::loadFile() {
	for (auto &[key, prop] : map) {
		prop.loadFile();
	}
}
