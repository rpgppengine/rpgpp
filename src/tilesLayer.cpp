#include "tilesLayer.hpp"

#include <variant>

#include "atlasTile.hpp"
#include "basicTypes.hpp"
#include "drawHelper.hpp"
#include "raylib.h"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "tile.hpp"
#include "tileset.hpp"

TilesLayer::TilesLayer() {}

void TilesLayer::unload() { tileSet.unload(); }

void TilesLayer::draw(float alpha) {
	this->alpha = alpha;
	if (!isTileSetValid()) return;

	Vector2 tileSizeVec = tileSet.getTileSize();
	if (tileSizeVec.x != tileSizeVec.y) return;	 // must be square

	int worldTileSize = tileSet.getTileSize().x * RPGPP_DRAW_MULTIPLIER;

	for (auto &[pos, tile] : map) {
		if (exists(pos)) {
			drawTile(pos);
		}
	}
}

void TilesLayer::drawTile(IVector key) {
	Tile tile = map[key];
	IVector atlasPos = tile.getAtlasTile().getAtlasCoords();

	drawTileAt(key, atlasPos, alpha);
}

void TilesLayer::drawTileAt(IVector worldTile, IVector atlasTile, float alpha) {
	float sourceTileSize = tileSet.getTileWidth();
	float worldTileSize = getWorldTileSize();

	Vector2 sourcePosition = {atlasTile.x * sourceTileSize, atlasTile.y * sourceTileSize};
	Rectangle sourceTileRec = {sourcePosition.x, sourcePosition.y, sourceTileSize, sourceTileSize};

	Vector2 position = {static_cast<float>(worldTile.x * worldTileSize),
						static_cast<float>(worldTile.y * worldTileSize)};
	Rectangle tileRec = {position.x, position.y, worldTileSize, worldTileSize};

	DrawTexturePro(tileSet.getTexture(), sourceTileRec, tileRec, {0.0f, 0.0f}, 0.0f, Fade(WHITE, alpha));
}

void TilesLayer::setAtVar(IVector pos, const RoomTileEntry &obj) {
	if (!obj.filled) {
		removeAt(pos);
	} else {
		TileBin bin = std::get<TileBin>(obj.obj);
		placeTile(pos, bin.atlasPos);
	}
}

RoomTileEntry TilesLayer::getAtVar(IVector pos) {
	RoomTileEntry entry;
	entry.filled = exists(pos);
	if (exists(pos)) {
		entry.obj = TileBin{pos, getAt(pos)->getAtlasTile().getAtlasCoords()};
	}
	return entry;
}

std::vector<RoomTileEntry> TilesLayer::getEntries() {
	std::vector<RoomTileEntry> vec{};
	for (auto &[key, val] : map) {
		if (exists(key)) {
			auto var = getAtVar(key);
			vec.push_back(var);
		}
	}
	return vec;
}

void TilesLayer::setWithArgument(IVector key, ElementProperty arg) {
	if (std::holds_alternative<Vector2>(arg)) {
		IVector atlasTilePos = std::get<Vector2>(arg);
		placeTile(key, atlasTilePos);
	}
}

void TilesLayer::placeTile(IVector tilePos, IVector atlasTilePos) {
	if (!IsTextureValid(tileSet.getTexture())) return;

	Tile tile;
	AtlasTile atlasTile = tileSet.getTile(atlasTilePos.toFloat());
	tile.place(atlasTile, tilePos.toFloat());

	setAt(tilePos, tile);
}

bool TilesLayer::isTileSetValid() { return IsTextureValid(tileSet.getTexture()); }

void TilesLayer::setTileSet(const TileSet &tileSet) { this->tileSet = tileSet; }

TileSet &TilesLayer::getTileSet() { return tileSet; }

int TilesLayer::getWorldTileSize() { return tileSet.getTileWidth() * RPGPP_DRAW_MULTIPLIER; }

void TilesLayer::loadBin(std::vector<TileBin> &vec) {
	for (auto &tileBin : vec) {
		placeTile(tileBin.worldPos, tileBin.atlasPos);
	}
}
