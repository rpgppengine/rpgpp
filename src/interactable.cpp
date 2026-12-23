#include "interactable.hpp"

#include <raylib.h>
#include <stdio.h>

#include <exception>
#include <map>
#include <memory>
#include <nlohmann/json_fwd.hpp>
#include <string>

#include "basicTypes.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "interfaceService.hpp"
#include "resource.hpp"
#include "scriptService.hpp"
#include "sol/error.hpp"
#include "sol/forward.hpp"
#include "sol/protected_function_result.hpp"
#include "sol/state.hpp"
#include "sol/state_handling.hpp"
#include "sol/state_view.hpp"
#include "sol/types.hpp"
#include "tilemap.hpp"

Interactable::Interactable()
	: type(), tilePos(), tileSize(0), absolutePos(), Resource(RPGPP_RESOURCE_INTERACTABLE), rect() {
	this->valid = false;
	this->onTouch = false;
}

Interactable::~Interactable() {
	if (luaEnv.valid()) {
		luaEnv.abandon();
	}
}

void Interactable::afterLoad() {
	if (luaEnv.valid()) return;

	luaEnv = Game::getScripts().createEnvironment();

	if (!scriptPath.empty()) {
		luaEnv["self"] = this;
		std::string luaCode = Game::getResources().getUnpacker().loadScript(scriptPath);

		auto res = ScriptService::getInstance().getState().safe_script(luaCode, luaEnv);
		if (!res.valid()) {
			sol::error err = res;
			TraceLog(TraceLogLevel::LOG_ERROR, "Script loading error for Interactable: %s", err.what());
		}
	}
}

void Interactable::loadFile() {
	if (luaEnv.valid()) return;

	luaEnv = ScriptService::getInstance().createEnvironment();

	if (!scriptPath.empty()) {
		luaEnv["self"] = this;
		std::string luaCode = LoadFileText(scriptPath.c_str());
		auto res = ScriptService::getInstance().getState().safe_script(luaCode, luaEnv);
		if (!res.valid()) {
			sol::error err = res;
			TraceLog(TraceLogLevel::LOG_ERROR, "Script loading error for Interactable: %s", err.what());
		}
	}
}

Interactable::Interactable(const std::string &path) : Resource(RPGPP_RESOURCE_INTERACTABLE) {
	/*
	char *jsonString = LoadFileText(path.c_str());
	json intJson = json::parse(jsonString);
	UnloadFileText(jsonString);

	type = GetFileNameWithoutExt(path.c_str());
	displayTitle = intJson.at("name");
	props = intJson.at("props");
	scriptPath = intJson.at("script");
	onTouch = intJson.at("onTouch");
	*/
}

Interactable::Interactable(const std::string &type, Vector2 tilePos, int tileSize)
	: Resource(RPGPP_RESOURCE_INTERACTABLE) {
	/*
	this->type = type;
	this->props = nlohmann::json::object();

	this->valid = true;
	this->onTouch = false;
	this->type = type;
	this->tilePos = tilePos;
	this->tileSize = tileSize;
	this->absolutePos = Vector2{0, 0};

	rect = Rectangle{tilePos.x * tileSize, tilePos.y * tileSize, static_cast<float>(tileSize),
					 static_cast<float>(tileSize)};
	*/
}

Interactable::Interactable(InteractableInRoomBin bin) : Resource(RPGPP_RESOURCE_INTERACTABLE) {
	/*
	this->type = bin.type;
	this->props = json::from_cbor(bin.propsCbor);

	// Vector2 tilePos = {static_cast<float>(bin.x), static_cast<float>(bin.y)};
	Vector2 tilePos = {0, 0};

	this->valid = true;
	this->onTouch = bin.onTouch;
	this->tilePos = tilePos;
	this->tileSize = _RPGPP_TILESIZE;
	this->absolutePos = Vector2{0, 0};

	rect = Rectangle{tilePos.x * tileSize, tilePos.y * tileSize, static_cast<float>(tileSize),
					 static_cast<float>(tileSize)};
	*/
}

bool Interactable::isValid() const { return this->valid; }

Rectangle Interactable::getRect() const { return this->rect; }

Vector2 Interactable::getWorldPos() const { return this->tilePos; }

bool Interactable::isOnTouch() const { return onTouch; }

void Interactable::setOnTouch(bool onTouch) { this->onTouch = onTouch; }

const std::string &Interactable::getType() const { return this->type; }

void Interactable::setType(const std::string &type) { this->type = type; }

void Interactable::setProp(const std::string &key, ElementProperty value) {
	auto t = luaEnv["props"];
	if (t.is<sol::table>()) {
		t[key] = value;
	}
}

ElementProperty Interactable::getProp(const std::string &key) {
	ElementProperty prop{};
	auto t = luaEnv["props"];
	if (t.is<sol::table>()) {
		prop = t[key];
	}
	return prop;
}

std::map<std::string, ElementProperty> Interactable::getProperties() {
	std::map<std::string, ElementProperty> map = {};

	if (!luaEnv.valid()) {
		TraceLog(TraceLogLevel::LOG_WARNING, "The environment of this Interactable is not valid.");
	}

	auto t = luaEnv["props"];
	if (t.is<sol::table>()) {
		for (auto &item : t.get<sol::table>()) {
			if (item.first.is<std::string>() && item.second.is<ElementProperty>()) {
				std::string propTitle = item.first.as<std::string>();
				auto propVal = item.second.as<ElementProperty>();

				map[propTitle] = propVal;
			}
		}
	}

	return map;
}

void Interactable::setProperties(std::map<std::string, ElementProperty> &map) {
	if (!luaEnv.valid()) {
		TraceLog(TraceLogLevel::LOG_WARNING, "The environment of this Interactable is not valid.");
	}

	auto t = luaEnv["props"];
	if (t.is<sol::table>()) {
		auto table = t.get<sol::table>();
		for (auto &[key, val] : map) {
			table[key] = val;
		}
		luaEnv["props"] = table;
	}
}

void Interactable::setScriptSourcePath(const std::string &newPath) { scriptPath = newPath; }

const std::string &Interactable::getScriptSourcePath() { return scriptPath; }

void Interactable::setScriptRef(const ScriptRef &newPath) { scriptPath = newPath.path; }

ScriptRef Interactable::getScriptRef() { return scriptPath; }

sol::environment &Interactable::getEnvironment() { return luaEnv; }

void Interactable::setDisplayTitle(const std::string &newTitle) { displayTitle = newTitle; }

std::string &Interactable::getDisplayTitle() { return displayTitle; }

void Interactable::interact() {
	auto &state = Game::getScripts().getState();

	if (luaEnv.valid()) {
		if (luaEnv["interact"].is<sol::function>()) {
			sol::protected_function_result res = luaEnv["interact"]();
			if (!res.valid()) {
				sol::error err = res;
				TraceLog(TraceLogLevel::LOG_ERROR, "Error invoking interact: %s", err.what());
			}
		}
	}
}
