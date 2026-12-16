#ifndef _RPGPP_ROOMLAYER_H
#define _RPGPP_ROOMLAYER_H

#include <map>

#include "basicTypes.hpp"
class RoomLayer {
public:
	bool debugDraw = false;
	int worldTileSize = 0;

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

	void removeAt(IVector key) { map.erase(key); }

	bool exists(IVector key) { return map.count(key) > 0; }

	std::map<IVector, T> &getMap() { return map; }

	virtual void setWithArgument(IVector key, ElementProperty arg) {}

	template <typename Archive>
	void serialize(Archive &a) {
		a(map);
	}
};

#endif
