#include "widgets/filePanels/roomPanel.hpp"

#include <memory>

#include "basicTypes.hpp"
#include "room.hpp"
#include "services/interface.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/worldView/roomCanvas.hpp"

using namespace editor;

RoomPanel::RoomPanel() {
	// Properties
	properties = std::make_shared<PropertyList>();
	properties->translationId = "Room.Props";
	properties->setPosition({1, -(PROPERTIES_WIDTH)}, {0, 0});
	properties->setSize({0, PROPERTIES_WIDTH}, {1, 0});
	add(properties);

	bindProp<Room, int>("Width", ROOM_WIDTH, &Room::getWorldWidth, &Room::setWorldWidth);
	bindProp<Room, int>("Height", ROOM_HEIGHT, &Room::getWorldHeight, &Room::setWorldHeight);
	bindProp<Room, MusicRef>("Music", ROOM_MUSICSOURCE, &Room::getMusicSourceRef, &Room::setMusicSourceRef);

	// Canvas
	canvas = std::make_shared<RoomCanvas>();
	canvas->setSize({1, -(PROPERTIES_WIDTH + INTERFACE_SPACING)}, {1, 0});
	add(canvas);
}

void RoomPanel::init() { refresh(); }

void RoomPanel::refresh() {
	Room &room = resource->as<Room>();

	properties->getProperty(ROOM_WIDTH)->setValue(room.getWorldWidth());
	properties->getProperty(ROOM_HEIGHT)->setValue(room.getWorldHeight());
	properties->getProperty(ROOM_MUSICSOURCE)->setValue(room.getMusicSourceRef());

	canvas->setRoom(&room);
}
