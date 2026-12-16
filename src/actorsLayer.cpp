#include "actorsLayer.hpp"

#include <cstddef>
#include <filesystem>
#include <string>
#include <variant>

#include "actor.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "raylib.h"
#include "roomLayer.hpp"

ActorsLayer::ActorsLayer() {}

void ActorsLayer::unload() {
	for (auto &[key, actor] : map) {
		actor.unload();
	}
}

void ActorsLayer::update() {
	for (auto &[key, actor] : map) {
		actor.update();
	}
}

void ActorsLayer::drawBeforeY(float y, float alpha) {
	for (auto &[key, actor] : map) {
		if (actor.getCollisionCenter().y <= y) {
			actor.draw();
		}
	}
}

void ActorsLayer::drawAfterY(float y, float alpha) {
	for (auto &[key, actor] : map) {
		if (actor.getCollisionCenter().y >= y) {
			actor.draw();
		}
	}
}

void ActorsLayer::setAt(IVector key, Actor &val) {
	Vector2 tileSizeVec = {static_cast<float>(worldTileSize), static_cast<float>(worldTileSize)};
	val.setTilePosition(key.toFloat(), tileSizeVec);
	RoomLayerT<Actor>::setAt(key, val);
}

void ActorsLayer::setWithArgument(IVector key, ElementProperty arg) {
	if (std::holds_alternative<std::string>(arg)) {
		std::string source = std::get<std::string>(arg);
	}
}

void ActorsLayer::placeActor(IVector key, const std::string &source) {
	bool valid = false;
	Actor actor;
	if (Game::instancePtr() != nullptr) {
		actor = Game::getResources().getUnpacker().loadT<Actor>(source, valid);
		actor.afterLoad();
	} else {
		std::filesystem::path fPath = GetWorkingDirectory();
		fPath /= source;
		actor = deserializeResource<Actor>(fPath, valid);
		actor.loadFile();
	}

	if (valid) {
		setAt(key, actor);
	}
}

void ActorsLayer::afterLoad() {
	for (auto &[key, actor] : map) {
		actor.afterLoad();
	}
}

void ActorsLayer::loadFile() {
	for (auto &[key, actor] : map) {
		actor.loadFile();
	}
}
