#include "propsLayer.hpp"

#include <string>
#include <variant>

#include "basicTypes.hpp"
#include "bins.hpp"
#include "drawHelper.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "prop.hpp"
#include "raylib.h"
#include "roomLayer.hpp"
#include "roomtypes.hpp"

PropsLayer::PropsLayer() {}

void PropsLayer::drawBeforeY(float y, float alpha) {
	for (auto &[key, prop] : map) {
		if (prop.getCollisionCenter().y <= y) {
			prop.alpha = alpha;
			prop.draw();
		}
	}
}

void PropsLayer::drawAfterY(float y, float alpha) {
	for (auto &[key, prop] : map) {
		if (prop.getCollisionCenter().y >= y) {
			prop.alpha = alpha;
			prop.draw();
		}
	}
}

void PropsLayer::setAt(IVector key, Prop &val) {
	val.setWorldTilePos(key.toFloat(), worldTileSize);

	int atlasTileSize = worldTileSize / RPGPP_DRAW_MULTIPLIER;
	val.setAtlasRect({0, 0, static_cast<float>(atlasTileSize), static_cast<float>(atlasTileSize)});

	RoomLayerT<Prop>::setAt(key, val);
}

void PropsLayer::setWithArgument(IVector key, ElementProperty arg) {
	if (std::holds_alternative<std::string>(arg)) {
		std::string source = std::get<std::string>(arg);
		placeProp(key, source);
	}
}

void PropsLayer::setAtVar(IVector pos, const RoomTileEntry &obj) {
	if (!obj.filled) {
		removeAt(pos);
	} else {
		PropInRoomBin bin = std::get<PropInRoomBin>(obj.obj);

		if (!exists(pos)) {
			placeProp(pos, bin.source);
		}

		Prop *prop = getAt(pos);
		prop->fullFilePath = bin.source;
		prop->setOnTouch(bin.onTouch);
		prop->preloadProps(bin.props);
		/*
		if (prop->getHasInteractable()) {
			auto &inter = prop->getInteractable();
			inter.setProperties(bin.props);
		}
		*/
	}
}

RoomTileEntry PropsLayer::getAtVar(IVector pos) {
	RoomTileEntry entry;
	entry.filled = exists(pos);
	if (exists(pos)) {
		PropInRoomBin bin;
		Prop *prop = getAt(pos);

		bin.tilePos = pos;
		bin.source = prop->fullFilePath;
		bin.onTouch = prop->isOnTouch();
		if (prop->getHasInteractable()) {
			auto &inter = prop->getInteractable();
			bin.props = inter.getProperties();
		}

		entry.obj = bin;
	}

	return entry;
}

std::vector<RoomTileEntry> PropsLayer::getEntries() {
	std::vector<RoomTileEntry> vec;
	for (auto &[key, val] : map) {
		if (exists(key)) {
			auto var = getAtVar(key);
			vec.push_back(var);
		}
	}
	return vec;
}

void PropsLayer::placeProp(IVector key, const std::string &source) {
	bool valid = false;
	Prop p;
	if (Game::instancePtr() != nullptr) {
		p = Game::getResources().getUnpacker().loadT<Prop>(source, valid);
		// p.afterLoad();
	} else {
		std::filesystem::path fPath = (GetWorkingDirectory());
		fPath /= source;

		p = deserializeResource<Prop>(fPath, valid);
		// p.loadFile();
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

void PropsLayer::loadBin(std::vector<PropInRoomBin> &bin) {
	for (auto &propBin : bin) {
		setAtVar(propBin.tilePos, {true, propBin});
	}
}
