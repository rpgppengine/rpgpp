#ifndef _RPGPP_TILESLAYER_H
#define _RPGPP_TILESLAYER_H

#include <vector>

#include "basicTypes.hpp"
#include "raylib.h"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "tile.hpp"
#include "tileset.hpp"

class TilesLayer : public RoomLayerT<Tile> {
private:
	float alpha = 1;
	TileSet tileSet;
	void drawTile(IVector key);

public:
	TilesLayer();

	void draw(float alpha = 1) override;
	void unload() override;

	void drawTileAt(IVector worldTile, IVector atlasTile, float alpha);

	void setAtVar(IVector pos, const RoomTileEntry &obj) override;
	RoomTileEntry getAtVar(IVector pos) override;
	std::vector<RoomTileEntry> getEntries() override;

	void setWithArgument(IVector key, ElementProperty arg) override;

	void placeTile(IVector tilePos, IVector atlasTilePos);
	bool isTileSetValid();
	void setTileSet(const TileSet &tileSet);
	TileSet &getTileSet();
	int getWorldTileSize();

	void loadBin(std::vector<TileBin> &vec);
};

#endif
