#include "widgets/filePanels/roomPanel.hpp"

#include <cstddef>
#include <cstdio>
#include <memory>
#include <set>
#include <utility>

#include "basicTypes.hpp"
#include "commands/mapBrushCommand.hpp"
#include "commands/mapModifyCommand.hpp"
#include "edui/container.hpp"
#include "edui/dropdown.hpp"
#include "edui/gui.hpp"
#include "raylib.h"
#include "room.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "services/interface.hpp"
#include "tilesLayer.hpp"
#include "widgets/filePanels/propertyFilePanel.hpp"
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

	layer->onSubmit.connect([this](RoomLayerObjVariant var) {
		RoomTool tool = toolbar->getCurrentTool();

		if (tool == TOOL_EDIT) {
			auto worldPos = canvas->getSelectedTile();
			bool shouldExecute = true;
			auto cmd = makeCommand(worldPos, shouldExecute);
			if (shouldExecute) exec(std::move(cmd));
		}
	});

	// toolbar
	toolbar = std::make_shared<RoomToolbar>();
	toolbar->setSize({1, -(PROPERTIES_WIDTH + INTERFACE_SPACING)}, {0, TOOLBAR_HEIGHT});
	add(toolbar);

	toolbar->onToolChanged.connect([this](RoomTool newTool) { onToolChange(newTool); });

	toolbar->onBrushToggled.connect([this](bool val) { canvas->setBrushMode(val); });

	// Layer picker
	layerDrop = std::make_shared<edui::Dropdown>();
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
		layer->getCurrentPage()->showTool(toolbar->getCurrentTool());
		canvas->layerId = static_cast<RoomLayerId>(newVal.idx);
	});

	// Command submission
	canvas->onTileClicked.connect([this](IVector worldPos) {
		RoomTool tool = toolbar->getCurrentTool();

		if (tool == TOOL_PLACE || tool == TOOL_ERASE || tool == TOOL_START) {
			bool shouldExecute = true;
			auto cmd = makeCommand(worldPos, shouldExecute);
			exec(std::move(cmd));
		}
		if (tool == TOOL_EDIT) {
			auto &layer = resource->as<Room>().getLayer(this->layer->getCurrentPageId());
			RoomTileEntry entry = layer.getAtVar(worldPos);
			this->layer->getCurrentPage()->setVariant(entry.obj, entry.filled);
		}
	});

	canvas->onBrush.connect([this](IVector worldPos) {
		RoomTool tool = toolbar->getCurrentTool();

		if (tool != TOOL_HAND && tool != TOOL_START) {
			auto &room = resource->as<Room>();
			RoomLayerId currentLayer = layer->getCurrentPageId();
			auto &layer = room.getLayer(currentLayer);

			if (brushPrevious.count(worldPos) == 0) {
				brushPrevious[worldPos] = layer.getAtVar(worldPos);
			}

			bool shouldExecute = true;
			auto cmd = makeCommand(worldPos, shouldExecute);
			cmd->execute();
		}
	});

	canvas->onBrushFinished.connect([this](std::set<IVector> brushTiles) {
		RoomTool tool = toolbar->getCurrentTool();
		if (tool == TOOL_PLACE || tool == TOOL_ERASE || tool == TOOL_EDIT) {
			pushBrushCommand(brushTiles);
			brushPrevious.clear();
		}
	});

	canvas->pagesWidget = layer;
	canvas->layerId = ROOM_TILES;
}

void RoomPanel::init() {
	Room &room = resource->as<Room>();
	room.loadTiles = false;

	for (auto &layer : room.getRoomLayers()) {
		layer->debugDraw = true;
	}

	layer->init(&room);
	refresh();
}

void RoomPanel::refresh() {
	Room &room = resource->as<Room>();

	layer->getPage(ROOM_TILES)->as<TilesLayerPanel>().init(room.getLayer(ROOM_TILES).as<TilesLayer>().getTileSet());

	properties->getProperty(ROOM_TILESET)->setValue(room.getTileSet());
	properties->getProperty(ROOM_WIDTH)->setValue(room.getWorldWidth());
	properties->getProperty(ROOM_HEIGHT)->setValue(room.getWorldHeight());
	properties->getProperty(ROOM_MUSICSOURCE)->setValue(room.getMusicSourceRef());

	if (canvas->tool == TOOL_EDIT) {
		auto &layer = resource->as<Room>().getLayer(this->layer->getCurrentPageId());
		RoomTileEntry entry = layer.getAtVar(canvas->getSelectedTile());
		this->layer->getCurrentPage()->setVariant(entry.obj, entry.filled);
	}

	canvas->setRoom(&room);
}

void RoomPanel::keyPressed(KeyboardKey key, edui::KeyModifier mod, bool hold) {
	PropertyFilePanel::keyPressed(key, mod, hold);

	if (!mod.alt) {
		handleKey(key);
	} else {
		handleAltKey(key);
	}
}

void RoomPanel::handleKey(KeyboardKey key) {
	if (key == KEY_B) {
		toolbar->toggleBrush();
		toolbar->unfocused();
		canvas->setBrushMode(toolbar->getBrush());
	}

	switch (key) {
		case KEY_Q:
			toolbar->setTool(TOOL_HAND);
			break;
		case KEY_W:
			toolbar->setTool(TOOL_PLACE);
			break;
		case KEY_E:
			toolbar->setTool(TOOL_ERASE);
			break;
		case KEY_R:
			toolbar->setTool(TOOL_EDIT);
			break;
		case KEY_T:
			toolbar->setTool(TOOL_START);
			break;
		default:
			break;
	}

	RoomTool newTool = toolbar->getCurrentTool();
	onToolChange(newTool);
}

void RoomPanel::handleAltKey(KeyboardKey key) {
	edui::DropdownValue newVal;
	newVal.idx = -1;
	switch (key) {
		case KEY_T:
			newVal.idx = static_cast<int>(ROOM_TILES);
			break;
		case KEY_C:
			newVal.idx = static_cast<int>(ROOM_COLLISIONS);
			break;
		case KEY_A:
			newVal.idx = static_cast<int>(ROOM_ACTORS);
			break;
		case KEY_P:
			newVal.idx = static_cast<int>(ROOM_PROPS);
			break;
		default:
			break;
	}

	if (newVal.idx > 0) {
		layerDrop->setValue(newVal);

		layer->showPage(static_cast<RoomLayerId>(newVal.idx));
		layer->getCurrentPage()->showTool(toolbar->getCurrentTool());
		canvas->layerId = static_cast<RoomLayerId>(newVal.idx);
	}
}

void RoomPanel::onToolChange(RoomTool newTool) {
	canvas->tool = newTool;

	auto pagePtr = layer->getCurrentPage();
	if (pagePtr != nullptr) {
		pagePtr->showTool(newTool);
		canvas->setSelectionMode(newTool == TOOL_EDIT);
	}
}

std::array<std::string, 4> RoomPanel::getLayerNames() {
	std::array<std::string, 4> arr;
	arr[ROOM_TILES] = "Tiles";
	arr[ROOM_COLLISIONS] = "Collisions";
	arr[ROOM_ACTORS] = "Actors";
	arr[ROOM_PROPS] = "Props";
	return arr;
}

std::unique_ptr<MapModifyCommand> RoomPanel::makeCommand(IVector pos, bool &shouldExecute) {
	RoomLayerId currentLayer = layer->getCurrentPageId();
	RoomTool tool = toolbar->getCurrentTool();

	Room &room = resource->as<Room>();
	auto &layerObj = room.getLayer(currentLayer);
	auto var = layer->getCurrentPage()->getVariant();

	auto cmd = std::make_unique<MapModifyCommand>();
	cmd->room = &resource->as<Room>();
	cmd->worldPos = pos;
	cmd->layerId = currentLayer;
	cmd->tool = tool;
	cmd->variant = var;

	shouldExecute = true;
	if (tool == TOOL_ERASE) {
		if (!layerObj.exists(pos)) {
			shouldExecute = false;
		}
	}

	return cmd;
}

void RoomPanel::pushBrushCommand(std::set<IVector> &tiles) {
	RoomLayerId currentLayer = layer->getCurrentPageId();
	RoomTool tool = toolbar->getCurrentTool();

	Room &room = resource->as<Room>();
	auto var = layer->getCurrentPage()->getVariant();

	auto cmd = std::make_unique<MapBrushCommand>();
	cmd->room = &room;
	cmd->tiles = tiles;
	cmd->layerId = currentLayer;
	cmd->tool = tool;
	cmd->variant = var;

	cmd->previous = brushPrevious;

	exec(std::move(cmd));
}
