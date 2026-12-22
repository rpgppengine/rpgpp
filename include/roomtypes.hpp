#ifndef ROOMTYPES_H
#define ROOMTYPES_H

#include <map>
#include <string>
#include <vector>

#include "basicTypes.hpp"
#include "cereal/cereal.hpp"
struct TileBin {
	IVector worldPos;
	IVector atlasPos;

	template <typename Archive>
	void serialize(Archive &a) {
		a(CEREAL_NVP(worldPos), CEREAL_NVP(atlasPos));
	}
};

struct ActorInRoomBin {
	std::string name;
	std::string source;
	IVector tilePos;
	std::string intType;
	std::vector<std::uint8_t> propsCbor;

	template <typename Archive>
	void serialize(Archive &a) {
		a(CEREAL_NVP(name), CEREAL_NVP(source), CEREAL_NVP(intType), CEREAL_NVP(propsCbor));
	}
};

struct PropInRoomBin {
	std::string source;
	IVector tilePos;
	bool onTouch;
	std::map<std::string, ElementProperty> props;

	template <typename Archive>
	void serialize(Archive &a) {
		a(CEREAL_NVP(source), CEREAL_NVP(tilePos), CEREAL_NVP(onTouch), CEREAL_NVP(props));
	}
};

struct InteractableInRoomBin {
	bool onTouch;
	std::string type;
	std::vector<std::uint8_t> propsCbor;

	template <typename Archive>
	void serialize(Archive &a) {
		a(CEREAL_NVP(type), CEREAL_NVP(onTouch), CEREAL_NVP(propsCbor));
	}
};

struct RoomData {
	std::string tileSet = "";
	std::vector<TileBin> tiles;
	std::vector<ActorInRoomBin> actors;
	std::vector<PropInRoomBin> props;
	std::vector<IVector> collisions;

	template <typename Archive>
	void serialize(Archive &a) {
		a(CEREAL_NVP(tiles), CEREAL_NVP(actors), CEREAL_NVP(collisions), CEREAL_NVP(props));
	}
};

typedef std::variant<TileBin, bool, ActorInRoomBin, PropInRoomBin> RoomLayerObjVariant;

#endif
