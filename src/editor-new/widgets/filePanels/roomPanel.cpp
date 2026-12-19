#include "widgets/filePanels/roomPanel.hpp"

#include <cstddef>
#include <cstdio>
#include <memory>

#include "basicTypes.hpp"
#include "commands/mapModifyCommand.hpp"
#include "edui/dropdown.hpp"
#include "edui/gui.hpp"
#include "room.hpp"
#include "services/interface.hpp"
#include "tilesLayer.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/layerPanels/tilesLayerPanel.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/roomLayerPages.hpp"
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

	// layer panel
	layer = std::make_shared<RoomLayerPages>();
	layer->setPosition({1, -(PROPERTIES_WIDTH)}, {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	layer->setSize({0, PROPERTIES_WIDTH}, {0, PROPERTIES_WIDTH});
	add(layer);

	// toolbar
	toolbar = std::make_shared<RoomToolbar>();
	toolbar->setSize({1, -(PROPERTIES_WIDTH + INTERFACE_SPACING)}, {0, TOOLBAR_HEIGHT});
	add(toolbar);

	toolbar->onToolChanged.connect([this](RoomTool newTool) {
		auto pagePtr = layer->getCurrentPage();
		if (pagePtr != nullptr) {
			pagePtr->showTool(newTool);
			canvas->setSelectionMode(newTool == TOOL_EDIT);
		}
	});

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

	layerDrop->onValueChanged.connect([this](edui::DropdownValue old, edui::DropdownValue newVal) {
		layer->showPage(static_cast<RoomLayerId>(newVal.idx));
	});

	// Command submission
	canvas->onTileClicked.connect([this](IVector worldPos) {
		RoomLayerId currentLayer = layer->getCurrentPageId();
		RoomTool tool = toolbar->getCurrentTool();

		if (tool == TOOL_PLACE || tool == TOOL_ERASE) {
			printf("%i \n", currentLayer);

			/*
			Room &room = resource->as<Room>();
			auto var = layer->getCurrentPage()->getVariant();
			room.getLayer(currentLayer).setAtVar(worldPos, {true, var});
			*/

			Room &room = resource->as<Room>();
			auto var = layer->getCurrentPage()->getVariant();

			auto cmd = std::make_unique<MapModifyCommand>();
			cmd->room = &resource->as<Room>();
			cmd->worldPos = worldPos;
			cmd->layerId = currentLayer;
			cmd->tool = tool;
			cmd->variant = var;

			exec(std::move(cmd));
		}
	});
}

void RoomPanel::init() {
	Room &room = resource->as<Room>();
	room.loadTiles = false;
	refresh();
}

void RoomPanel::refresh() {
	Room &room = resource->as<Room>();

	layer->getPage(ROOM_TILES)->as<TilesLayerPanel>().init(room.getLayer(ROOM_TILES).as<TilesLayer>().getTileSet());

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
