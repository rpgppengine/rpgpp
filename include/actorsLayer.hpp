#ifndef _RPGPP_ACTORSLAYER_H
#define _RPGPP_ACTORSLAYER_H

#include <string>
#include <vector>

#include "actor.hpp"
#include "basicTypes.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"

class ActorsLayer : public RoomLayerT<Actor> {
public:
	ActorsLayer();
	void update() override;
	void unload() override;

	void drawBeforeY(float y, float alpha = 1) override;
	void drawAfterY(float y, float alpha = 1) override;

	void setAt(IVector key, Actor &val) override;
	void setWithArgument(IVector key, ElementProperty arg) override;

	void setAtVar(IVector pos, const RoomTileEntry &obj) override;
	RoomTileEntry getAtVar(IVector pos) override;
	std::vector<RoomTileEntry> getEntries() override;

	void placeActor(IVector key, const std::string &source);

	void afterLoad() override;
	void loadFile() override;

	void loadBin(std::vector<ActorInRoomBin> &bin);
};

#endif
