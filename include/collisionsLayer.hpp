#ifndef _RPGPP_COLLISIONSLAYER_H
#define _RPGPP_COLLISIONSLAYER_H

#include "basicTypes.hpp"
#include "roomLayer.hpp"

class CollisionsLayer : public RoomLayerT<bool> {
private:
	float alpha = 1;

public:
	CollisionsLayer();
	void draw(float alpha = 1) override;
	void setWithArgument(IVector key, ElementProperty arg) override;

	void setAtVar(IVector pos, const RoomTileEntry &obj) override;
	RoomTileEntry getAtVar(IVector pos) override;
	std::vector<RoomTileEntry> getEntries() override;

	void drawTile(IVector pos);
	void placeCollision(IVector pos);

	void loadBin(std::vector<IVector> &bin);
};

#endif
