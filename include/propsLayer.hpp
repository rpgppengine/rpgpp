#ifndef _RPGPP_PROPSLAYER_H
#define _RPGPP_PROPSLAYER_H

#include <string>
#include <vector>

#include "basicTypes.hpp"
#include "prop.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"

class PropsLayer : public RoomLayerT<Prop> {
public:
	PropsLayer();

	void drawBeforeY(float y, float alpha = 1) override;
	void drawAfterY(float y, float alpha = 1) override;

	void setAt(IVector key, Prop &val) override;
	void setWithArgument(IVector key, ElementProperty arg) override;

	void setAtVar(IVector pos, const RoomTileEntry &obj) override;
	RoomTileEntry getAtVar(IVector pos) override;
	std::vector<RoomTileEntry> getEntries() override;

	void placeProp(IVector key, const std::string &source);

	void afterLoad() override;
	void loadFile() override;

	void loadBin(std::vector<PropInRoomBin> &bin);
};

#endif
