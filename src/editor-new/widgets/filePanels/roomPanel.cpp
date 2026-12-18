#include "widgets/filePanels/roomPanel.hpp"

#include <memory>

#include "basicTypes.hpp"
#include "edui/dropdown.hpp"
#include "edui/gui.hpp"
#include "room.hpp"
#include "services/interface.hpp"
#include "tilesLayer.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/layerPanels/tilesLayerPanel.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/roomToolbar.hpp"
#include "widgets/worldView/roomCanvas.hpp"

using namespace editor;

RoomPanel::RoomPanel() {
	// Properties
	properties = std::make_shared<PropertyList>();
	properties->translationId = "Room.Props";
	properties->setPosition({1, -PROPERTIES_WIDTH}, {0, (PROPERTIES_WIDTH + INTERFACE_SPACING +
														 edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)});
	properties->setSize({0, PROPERTIES_WIDTH},
						{1, -(PROPERTIES_WIDTH + INTERFACE_SPACING + edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)});
	add(properties);

	bindProp<Room, TileSetRef>("TileSet", ROOM_TILESET, &Room::getTileSet, &Room::setTileSet);
	bindProp<Room, int>("Width", ROOM_WIDTH, &Room::getWorldWidth, &Room::setWorldWidth);
	bindProp<Room, int>("Height", ROOM_HEIGHT, &Room::getWorldHeight, &Room::setWorldHeight);
	bindProp<Room, MusicRef>("Music", ROOM_MUSICSOURCE, &Room::getMusicSourceRef, &Room::setMusicSourceRef);

	// Canvas
	canvas = std::make_shared<RoomCanvas>();
	canvas->setPosition({0, 0}, {0, (TOOLBAR_HEIGHT + INTERFACE_SPACING)});
	canvas->setSize({1, -(PROPERTIES_WIDTH + INTERFACE_SPACING)}, {1, -(TOOLBAR_HEIGHT + INTERFACE_SPACING)});
	add(canvas);

	//
	layerPanel = std::make_shared<TilesLayerPanel>();
	layerPanel->setPosition({1, -(PROPERTIES_WIDTH)}, {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	layerPanel->setSize({0, PROPERTIES_WIDTH}, {0, PROPERTIES_WIDTH});
	add(layerPanel);

	// toolbar
	auto toolbar = std::make_shared<RoomToolbar>();
	toolbar->setSize({1, -(PROPERTIES_WIDTH + INTERFACE_SPACING)}, {0, TOOLBAR_HEIGHT});
	add(toolbar);

	// Layer picker
	auto layerDrop = std::make_shared<edui::Dropdown>();
	layerDrop->translationId = "Room.Layers";
	layerDrop->setPosition({1, -PROPERTIES_WIDTH}, {0, 0});
	layerDrop->setSize({0, PROPERTIES_WIDTH}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(layerDrop);

	auto layerNames = getLayerNames();
	for (auto &name : layerNames) {
		layerDrop->addItem(name);
	}
}

void RoomPanel::init() { refresh(); }

void RoomPanel::refresh() {
	Room &room = resource->as<Room>();

	layerPanel->init(room.getLayer(ROOM_TILES).as<TilesLayer>().getTileSet());

	properties->getProperty(ROOM_TILESET)->setValue(room.getTileSet());
	properties->getProperty(ROOM_WIDTH)->setValue(room.getWorldWidth());
	properties->getProperty(ROOM_HEIGHT)->setValue(room.getWorldHeight());
	properties->getProperty(ROOM_MUSICSOURCE)->setValue(room.getMusicSourceRef());

	canvas->setRoom(&room);
}

std::array<std::string, 4> RoomPanel::getLayerNames() {
	std::array<std::string, 4> arr;
	arr[ROOM_TILES] = "Tiles";
	arr[ROOM_COLLISIONS] = "Collisions";
	arr[ROOM_ACTORS] = "Actors";
	arr[ROOM_PROPS] = "Props";
	return arr;
}
