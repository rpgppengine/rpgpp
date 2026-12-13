#include "varValueFactory.hpp"

#include <string>

#include "basicTypes.hpp"
#include "raylib.h"

VarValueFactory::VarValueFactory() {
	addT<int>("int");
	addT<bool>("bool");
	addT<std::string>("string");
	addT<Rectangle>("Rectangle");
	addT<Color>("Color");
	addT<FontRef>("FontRef");
	addT<ImageRef>("ImageRef");
	addT<VerticalAlignment>("VerticalAlignment");
	addT<HorizontalAlignment>("HorizontalAlignment");
	addT<UIElementRef>("UIElementRef");
	addT<NPatchInfo>("NPatchInfo");
	addT<InputC>("InputC");
	addT<StringVector>("StringVector");
	addT<Vector2>("Vector2");
	addT<TileSetRef>("TileSetRef");
	addT<ScriptRef>("ScriptRef");
	addT<InteractableRef>("InteractableRef");
}

std::string VarValueFactory::getTitle(ElementProperty &prop) {
	std::string res = "Unknwon";
	auto index = prop.index();
	for (auto &[key, value] : entries) {
		if (value.index == index) {
			res = key;
			break;
		}
	}
	return res;
}
