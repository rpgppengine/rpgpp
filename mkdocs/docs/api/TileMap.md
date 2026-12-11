# TileMap

## GetWorldSizeInTiles


```lua
(method) TileMap:GetWorldSizeInTiles()
  -> Vector2
```

 Get the size of this TileMap in tiles.

## SetEmptyTile


```lua
(method) TileMap:SetEmptyTile(worldPos: Vector2)
```

 Set the tile at the specified world position to be empty (not drawn).

## SetTile


```lua
(method) TileMap:SetTile(worldPos: Vector2, atlasPos: Vector2)
```

 Set the tile at the specified world position to be a tile at the
 specified atlas position from the TileSet