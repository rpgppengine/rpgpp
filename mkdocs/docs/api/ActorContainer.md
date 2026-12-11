# ActorContainer

## Exists


```lua
(method) ActorContainer:Exists(roomName: string)
  -> boolean
```

 Whether an Actor with such a name exists in the current room.

## Get


```lua
(method) ActorContainer:Get(roomName: any)
  -> Actor
```

 Get an Actor by its in-room name.

## Push


```lua
(method) ActorContainer:Push(pos: Vector2, typeName: string, roomName: string)
```

 Add a new Actor at this tile position of this type. It will have this in-room name.

## Remove


```lua
(method) ActorContainer:Remove(roomName: string)
```

 Remove an Actor with this in-room name.