#ifndef _RPGPP_COLLISIONSLAYER_H
#define _RPGPP_COLLISIONSLAYER_H

#include "basicTypes.hpp"
#include "roomLayer.hpp"

class CollisionsLayer : public RoomLayerT<bool> {
public:
	CollisionsLayer();
	void draw(float alpha = 1) override;
	void setWithArgument(IVector key, ElementProperty arg) override;

	void placeCollision(IVector pos);
};

#endif
