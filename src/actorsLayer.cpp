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
#include "roomtypes.hpp"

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
			actor.alpha = alpha;
			actor.draw();
		}
	}
}

void ActorsLayer::drawAfterY(float y, float alpha) {
	for (auto &[key, actor] : map) {
		if (actor.getCollisionCenter().y >= y) {
			actor.alpha = alpha;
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

void ActorsLayer::setAtVar(IVector pos, const RoomTileEntry &obj) {
	if (!obj.filled) {
		removeAt(pos);
	} else {
		ActorInRoomBin bin = std::get<ActorInRoomBin>(obj.obj);

		if (!exists(pos)) {
			placeActor(pos, bin.source);
		}

		Actor *actor = getAt(pos);
		actor->fullFilePath = bin.source;
		actor->preloadProps(bin.props);
	}
}

RoomTileEntry ActorsLayer::getAtVar(IVector pos) {
	RoomTileEntry entry;
	entry.filled = exists(pos);
	if (entry.filled) {
		ActorInRoomBin bin;
		Actor *actor = getAt(pos);

		bin.tilePos = actor->getTilePosition();
		bin.source = actor->fullFilePath;
		if (actor->getHasInteractable()) {
			bin.props = actor->getInteractableRef().getProperties();
		}

		entry.obj = bin;
	}

	return entry;
}

std::vector<RoomTileEntry> ActorsLayer::getEntries() {
	std::vector<RoomTileEntry> vec;
	for (auto &[key, val] : map) {
		if (exists(key)) {
			auto var = getAtVar(key);
			vec.push_back(var);
		}
	}
	return vec;
}

void ActorsLayer::placeActor(IVector key, const std::string &source) {
	bool valid = false;
	Actor actor;
	if (Game::instancePtr() != nullptr) {
		actor = Game::getResources().getUnpacker().loadT<Actor>(source, valid);
	} else {
		std::filesystem::path fPath = GetWorkingDirectory();
		fPath /= source;
		actor = deserializeResource<Actor>(fPath, valid);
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

void ActorsLayer::loadBin(std::vector<ActorInRoomBin> &bin) {
	for (auto &actorBin : bin) {
		setAtVar(actorBin.tilePos, {true, actorBin});
	}
}
