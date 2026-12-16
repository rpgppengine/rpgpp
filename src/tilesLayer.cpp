#include "tilesLayer.hpp"

#include <variant>

#include "atlasTile.hpp"
#include "basicTypes.hpp"
#include "drawHelper.hpp"
#include "raylib.h"
#include "tile.hpp"

TilesLayer::TilesLayer() {}

void TilesLayer::unload() { tileSet.unload(); }

void TilesLayer::draw(float alpha) {
	this->alpha = alpha;
	if (!IsTextureValid(tileSet.getTexture())) return;

	Vector2 tileSizeVec = tileSet.getTileSize();
	if (tileSizeVec.x != tileSizeVec.y) return;	 // must be square

	int worldTileSize = tileSet.getTileSize().x * RPGPP_DRAW_MULTIPLIER;

	for (auto &[pos, tile] : map) {
		drawTile(pos);
	}
}

void TilesLayer::drawTile(IVector key) {
	float sourceTileSize = tileSet.getTileSize().x;
	float worldTileSize = sourceTileSize * RPGPP_DRAW_MULTIPLIER;

	Vector2 sourcePosition = {key.x * sourceTileSize, key.y * sourceTileSize};
	Rectangle sourceTileRec = {sourcePosition.x, sourcePosition.y, sourceTileSize, sourceTileSize};

	Vector2 position = {static_cast<float>(key.x * worldTileSize), static_cast<float>(key.y * worldTileSize)};
	Rectangle tileRec = {position.x, position.y, worldTileSize, worldTileSize};

	DrawTexturePro(tileSet.getTexture(), sourceTileRec, tileRec, {0.0f, 0.0f}, 0.0f, Fade(WHITE, alpha));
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

void TilesLayer::setTileSet(const TileSet &tileSet) { this->tileSet = tileSet; }
