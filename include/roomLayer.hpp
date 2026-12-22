#ifndef _RPGPP_ROOMLAYER_H
#define _RPGPP_ROOMLAYER_H

#include <map>
#include <vector>

#include "basicTypes.hpp"
#include "roomtypes.hpp"

struct RoomTileEntry {
	bool filled = false;
	RoomLayerObjVariant obj;
};

class RoomLayer {
public:
	bool debugDraw = false;
	bool loadActive = true;
	int worldTileSize = 0;

	virtual void setAtVar(IVector pos, const RoomTileEntry &obj) {}
	virtual RoomTileEntry getAtVar(IVector pos) { return {false, {}}; }
	virtual std::vector<RoomTileEntry> getEntries() { return {}; }

	virtual void update() {}
	virtual void unload() {}

	virtual void draw(float alpha = 1) { drawAfterY(-1, alpha); }

	virtual void drawBeforeY(float y, float alpha = 1) {}
	virtual void drawAfterY(float y, float alpha = 1) {}

	void setWorldTileSize(int worldTileSize) { this->worldTileSize = worldTileSize; }
	virtual void afterLoad() {}
	virtual void loadFile() {}

	Rectangle getTileRect(IVector pos) {
		Vector2 position = {static_cast<float>(pos.x * worldTileSize), static_cast<float>(pos.y * worldTileSize)};
		Rectangle rect = {position.x, position.y, static_cast<float>(worldTileSize), static_cast<float>(worldTileSize)};
		return rect;
	}

	virtual bool exists(IVector key) { return false; }
	virtual void removeAt(IVector key) {}

	template <typename T>
	T &as() {
		return static_cast<T &>(*this);
	}
};

template <typename T>
class RoomLayerT : public RoomLayer {
protected:
	std::map<IVector, T> map = {};

public:
	RoomLayerT() {}

	T *getAt(IVector key) {
		T *res = nullptr;
		if (map.count(key) > 0) {
			res = &map[key];
		}
		return res;
	}

	virtual void setAt(IVector key, T &val) { map[key] = val; }

	void removeAt(IVector key) override {
		auto it = map.find(key);
		if (it != map.end()) {
			map.erase(it);
		}
	}

	bool exists(IVector key) override { return map.count(key) > 0; }

	std::map<IVector, T> &getMap() { return map; }

	virtual void setWithArgument(IVector key, ElementProperty arg) {}

	template <typename Archive>
	void serialize(Archive &a) {
		a(map);
	}
};

#endif
