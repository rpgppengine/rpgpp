#include "room.hpp"

#include <raylib.h>

#include <cstdio>
#include <memory>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <utility>
#include <vector>

#include "actor.hpp"
#include "actorContainer.hpp"
#include "actorsLayer.hpp"
#include "basicTypes.hpp"
#include "bins.hpp"
#include "collisionsContainer.hpp"
#include "collisionsLayer.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "interactable.hpp"
#include "interactablesContainer.hpp"
#include "prop.hpp"
#include "propsContainer.hpp"
#include "propsLayer.hpp"
#include "resource.hpp"
#include "roomLayer.hpp"
#include "roomtypes.hpp"
#include "tilemap.hpp"
#include "tilesLayer.hpp"
#include "tileset.hpp"

using json = nlohmann::json;

Room::Room() : Resource(RPGPP_RESOURCE_ROOM) {
	this->lock = false;

	Camera2D initialCamera;
	initialCamera.offset = Vector2{0, 0};
	initialCamera.target = Vector2{0, 0};
	initialCamera.rotation = 0.0f;
	initialCamera.zoom = 1.0f;
	this->camera = initialCamera;

	this->worldTileSize = 48;
	this->musicSource = "";
	this->interactables = std::make_unique<InteractablesContainer>();
	this->collisions = std::make_unique<CollisionsContainer>();
	this->props = std::make_unique<PropsContainer>();
	this->tileMap = std::make_unique<TileMap>();
	this->actors = std::make_unique<ActorContainer>();
	this->player = std::make_unique<Player>();

	//
	roomLayers[ROOM_TILES] = std::make_unique<TilesLayer>();
	roomLayers[ROOM_COLLISIONS] = std::make_unique<CollisionsLayer>();
	roomLayers[ROOM_PROPS] = std::make_unique<PropsLayer>();
	roomLayers[ROOM_ACTORS] = std::make_unique<ActorsLayer>();
	for (auto &layer : roomLayers) {
		layer->setWorldTileSize(worldTileSize);
	}
}

void Room::afterLoad() {
	bool tileSetValid = false;
	auto ts = Game::getResources().getUnpacker().loadT<TileSet>(binData.tileSet, tileSetValid);
	ts.afterLoad();

	roomLayers[ROOM_TILES]->as<TilesLayer>().setTileSet(ts);

	setupLayersFromBin();

	for (auto &layer : roomLayers) {
		layer->afterLoad();
	}

	player->setFromBin(Game::getResources().getUnpacker().getMinData().gameSet.playerActorPath);
	player->setTilePosition(startTile);

	// play music
	if (!musicSource.empty()) {
		Game::getSounds().loadMusic(musicSource);
		Game::getSounds().playMusic();
	} else {
		Game::getSounds().unload();
	}
}

void Room::loadFile() {
	bool tileSetValid = false;
	auto ts = deserializeResource<TileSet>(binData.tileSet, tileSetValid);
	ts.loadFile();

	roomLayers[ROOM_TILES]->as<TilesLayer>().setTileSet(ts);

	setupLayersFromBin();

	for (auto &layer : roomLayers) {
		layer->loadFile();
	}
}

void Room::setupLayersFromBin() {
	if (loadTiles) {
		roomLayers[ROOM_TILES]->as<TilesLayer>().loadBin(binData.tiles);
		roomLayers[ROOM_COLLISIONS]->as<CollisionsLayer>().loadBin(binData.collisions);
		roomLayers[ROOM_PROPS]->as<PropsLayer>().loadBin(binData.props);
		roomLayers[ROOM_ACTORS]->as<ActorsLayer>().loadBin(binData.actors);
	}
}

void Room::beforeSave() {
	binData.tiles = {};
	binData.collisions = {};
	binData.props = {};
	binData.actors = {};

	for (auto &tile : roomLayers[ROOM_TILES]->getEntries()) {
		binData.tiles.push_back(std::get<TileBin>(tile.obj));
	}
	for (auto &tile : roomLayers[ROOM_COLLISIONS]->as<CollisionsLayer>().getMap()) {
		binData.collisions.push_back(tile.first);
	}
	for (auto &tile : roomLayers[ROOM_PROPS]->getEntries()) {
		binData.props.push_back(std::get<PropInRoomBin>(tile.obj));
	}
	for (auto &tile : roomLayers[ROOM_ACTORS]->getEntries()) {
		binData.actors.push_back(std::get<ActorInRoomBin>(tile.obj));
	}
}

Room::Room(const std::string &fileName, int tileSize, bool createPlayer) : Resource(RPGPP_RESOURCE_ROOM) {
	/*
	this->lock = false;

	Camera2D initialCamera;
	initialCamera.offset = Vector2{0, 0};
	initialCamera.target = Vector2{0, 0};
	initialCamera.rotation = 0.0f;
	initialCamera.zoom = 1.0f;
	this->camera = initialCamera;

	this->musicSource = "";
	this->worldTileSize = tileSize;

	char *jsonString = LoadFileText(fileName.c_str());
	json roomJson = json::parse(jsonString);
	UnloadFileText(jsonString);

	std::vector<int> startPosVec = roomJson.at("start_pos");
	startTile = Vector2{static_cast<float>(startPosVec[0]), static_cast<float>(startPosVec[1])};

	this->interactables = std::make_unique<InteractablesContainer>();
	this->collisions = std::make_unique<CollisionsContainer>();
	this->actors = std::make_unique<ActorContainer>();
	this->props = std::make_unique<PropsContainer>();
	this->tileMap = std::make_unique<TileMap>(fileName);

	if (createPlayer) {
		auto actor = std::make_unique<Actor>(DEFAULT_PLAYER_PATH);
		actor->setTilePosition(Vector2{startTile.x, startTile.y}, tileMap->getTileSet()->getTileSize());
		auto initialPlayer = std::make_unique<Player>(std::move(actor));

		this->addPlayer(std::move(initialPlayer));
	}

	std::vector<std::vector<int>> collisionsVec = roomJson.at("collision");
	for (auto v : collisionsVec) {
		int x = v[0];
		int y = v[1];

		collisions->pushObject({x, y}, false);
	}

	std::map<std::string, nlohmann::basic_json<>> propsVec = roomJson.at("props");
	for (auto const &[key, value] : propsVec) {
		int count = 0;
		char **textSplit = TextSplit(key.c_str(), ';', &count);
		if (count != 2) return;
		int x = std::stoi(std::string(textSplit[0]));
		int y = std::stoi(std::string(textSplit[1]));

		auto propVec = value;
		auto p = std::make_unique<Prop>(propVec.at("src"));
		p->setWorldTilePos(Vector2{static_cast<float>(x), static_cast<float>(y)}, worldTileSize);

		p->getInteractable()->setProps(propVec.at("props"));

		props->pushObject({x, y}, std::move(p));
	}

	std::map<std::string, nlohmann::json> actorsVec = roomJson.at("actors");
	for (auto const &[key, value] : actorsVec) {
		int count = 0;
		char **textSplit = TextSplit(key.c_str(), ';', &count);
		if (count != 2) return;
		int x = std::stoi(std::string(textSplit[0]));
		int y = std::stoi(std::string(textSplit[1]));

		auto a = std::make_unique<Actor>(value.at("source"));
		a->setTilePosition(Vector2{static_cast<float>(x), static_cast<float>(y)}, tileMap->getTileSet()->getTileSize());

		std::string intType = value.at("intType");

		if (intType.empty()) {
			a->setHasInteractable(false);
		} else {
			a->setHasInteractable(true);
			a->getInteractable()->setType(intType);
			a->getInteractable()->setProps(value.at("props"));
		}

		// actors->getActors()[value.at("name")] = std::move(a);
	}

	interactables->addJsonData(roomJson.at("interactables"));

	musicSource = roomJson.at("music_source");
	*/
}

Room::Room(std::unique_ptr<TileMap> tileMap) : Room() { this->tileMap = std::move(tileMap); }

Room::Room(const RoomBin &bin) : Room() {
	/*
	this->worldTileSize = 48;

	this->interactables = std::make_unique<InteractablesContainer>();
	this->collisions = std::make_unique<CollisionsContainer>();
	this->actors = std::make_unique<ActorContainer>();
	this->props = std::make_unique<PropsContainer>();

	this->tileMap = std::make_unique<TileMap>(bin);

	ActorBin actorBin;

	if (Game::getBin().gameSet.playerActorPath.empty()) {
		actorBin = Game::getBin().actors["playerActor"];
	} else {
		std::string playerActorName = GetFileNameWithoutExt(Game::getBin().gameSet.playerActorPath.c_str());
		actorBin = Game::getBin().actors[playerActorName];
	}

	auto actor = std::make_unique<Actor>(actorBin);
	actor->setTilePosition(Vector2{static_cast<float>(bin.startPoint.x), static_cast<float>(bin.startPoint.y)},
						   tileMap->getTileSet()->getTileSize());
	printf("%s \n", actor->getSourcePath().c_str());
	auto initialPlayer = std::make_unique<Player>(std::move(actor));

	this->addPlayer(std::move(initialPlayer));

	interactables->addBinVector(bin.interactables);

	for (auto collisionBin : bin.collisions) {
		collisions->pushObject(collisionBin, false);
	}

	for (auto const &propSource : bin.props) {
		for (auto const &propBin : Game::getBin().props) {
			std::string actualSource = GetFileNameWithoutExt(propSource.name.c_str());
			if (propBin.name == actualSource) {
				auto p = std::make_unique<Prop>(propBin);
				p->setWorldTilePos(
					Vector2{static_cast<float>(propSource.tilePos.x), static_cast<float>(propSource.tilePos.y)},
					worldTileSize);
				p->getInteractable()->setProps(nlohmann::json::from_cbor(propSource.propsCbor));

				props->pushObject(propSource.tilePos, std::move(p));
				break;
			}
		}
	}

	for (const auto &actorSource : bin.actors) {
		for (const auto [name, actorBin] : Game::getBin().actors) {
			std::string sourceFileName = GetFileName(actorSource.source.c_str());
			if (actorBin.name == sourceFileName) {
				auto a = std::make_unique<Actor>(actorBin);
				a->setTilePosition(
					Vector2{static_cast<float>(actorSource.tilePos.x), static_cast<float>(actorSource.tilePos.y)},
					tileMap->getTileSet()->getTileSize());
				if (!actorSource.intType.empty()) {
					a->setHasInteractable(true);
					a->getInteractable()->setType(actorSource.intType);
					a->getInteractable()->setProps(nlohmann::json::from_cbor(actorSource.propsCbor));
				}
				// actors->getActors()[actorSource.name] = std::move(a);
				break;
			}
		}
	}

	musicSource = bin.musicSource;

	if (!bin.musicSource.empty()) {
		Game::getSounds().loadMusic(bin.musicSource);
		Game::getSounds().playMusic();
	} else {
		Game::getSounds().unload();
	}
	*/
}

void Room::unload() const {
	/*
	tileMap->unload();

	for (auto &[vect, actor] : actors->getObjects()) {
		actor.actor.unload();
	}
	*/
	for (auto &layer : roomLayers) {
		layer->unload();
	}

	player->unload();
}

void Room::update() {
	/*
	for (auto &[vect, actor] : actors->getObjects()) {
		actor.actor.update();
	}
	*/
	for (auto &layer : roomLayers) {
		layer->update();
	}
	player->update();
	if (!lock) updateCamera();
}

void Room::updateCamera() {
	Vector2 playerPos = player->getCenterPosition();
	Vector2 cameraOffset = {0, 0};
	Vector2 cameraTarget = {0, 0};

	if (playerPos.x >= 320.0f) {
		cameraOffset.x = 320.0f;
		cameraTarget.x = playerPos.x;
	}
	if (playerPos.y >= 240.0f) {
		cameraOffset.y = 240.0f;
		cameraTarget.y = playerPos.y;
	}
	camera.target = cameraTarget;
	camera.offset = cameraOffset;
}

void Room::draw() const {
	BeginMode2D(camera);

	// this->tileMap->draw();
	roomLayers[ROOM_TILES]->draw();

	/*
	bool debugDraw = true;

	if (Game::isUsingBin()) {
		debugDraw = Game::getBin().gameSet.debugDraw;
	}

	if (debugDraw) {
		for (auto i : interactables->getList()) {
			auto rect = Rectangle{i->getWorldPos().x * static_cast<float>(getWorldTileSize()),
								  i->getWorldPos().y * static_cast<float>(getWorldTileSize()),
								  static_cast<float>(getWorldTileSize()), static_cast<float>(getWorldTileSize())};
			DrawRectangleRec(rect, Fade(YELLOW, 0.5f));
		}
		for (auto &[vect, value] : collisions->getObjects()) {
			auto rect =
				Rectangle{vect.x * static_cast<float>(worldTileSize), vect.y * static_cast<float>(worldTileSize),
						  static_cast<float>(worldTileSize), static_cast<float>(worldTileSize)};
			DrawRectangleRec(rect, Fade(RED, 0.5f));
		}
	}
	*/

	/*
	for (auto &[pos, prop] : props->getObjects()) {
		if (prop->getCollisionCenter().y <= player->getCollisionCenterPos().y) {
			prop->draw();
		}
	}
	for (auto &[name, entry] : actors->getObjects()) {
		auto &actor = entry.actor;
		if (actor.getCollisionCenter().y <= player->getCollisionCenterPos().y) {
			actor.draw();
		}
	}
	*/
	roomLayers[ROOM_PROPS]->drawBeforeY(player->getCollisionCenterPos().y);
	roomLayers[ROOM_ACTORS]->drawBeforeY(player->getCollisionCenterPos().y);

	player->draw();

	/*
	for (auto &[pos, prop] : props->getObjects()) {
		if (prop->getCollisionCenter().y > player->getCollisionCenterPos().y) {
			prop->draw();
		}
	}
	for (auto &[name, entry] : actors->getObjects()) {
		auto &actor = entry.actor;
		if (actor.getCollisionCenter().y > player->getCollisionCenterPos().y) {
			actor.draw();
		}
	}
	*/
	roomLayers[ROOM_PROPS]->drawAfterY(player->getCollisionCenterPos().y);
	roomLayers[ROOM_ACTORS]->drawAfterY(player->getCollisionCenterPos().y);

	roomLayers[ROOM_COLLISIONS]->draw();

	EndMode2D();
}

void Room::setWorldTileSize(int tileSize) { this->worldTileSize = tileSize; }

int Room::getWorldTileSize() const { return worldTileSize; }

Rectangle Room::getWorldTileRect(IVector tile) {
	Vector2 position = {static_cast<float>(worldTileSize * tile.x), static_cast<float>(worldTileSize * tile.y)};
	Rectangle res = {position.x, position.y, static_cast<float>(worldTileSize), static_cast<float>(worldTileSize)};
	return res;
}

void Room::setLock(bool val) { this->lock = val; }

void Room::addPlayer(std::unique_ptr<Player> newPlayer) { this->player = std::move(newPlayer); }

Player &Room::getPlayer() const { return *player; }

TileMap *Room::getTileMap() const { return this->tileMap.get(); }

void Room::setTileMap(TileMap *newTileMap) { tileMap.reset(newTileMap); }

TileSetRef Room::getTileSet() { return binData.tileSet; }

void Room::setTileSet(const TileSetRef &tileSet) { binData.tileSet = tileSet.path; }

std::string Room::getMusicSource() const { return musicSource; }

void Room::setMusicSource(const std::string_view &newMusicSource) { this->musicSource = newMusicSource; }

MusicRef Room::getMusicSourceRef() const { return musicSource; }

void Room::setMusicSourceRef(const MusicRef &newMusicSource) { musicSource = newMusicSource.path; }

Vector2 Room::getStartTile() const { return startTile; }

void Room::setStartTile(Vector2 newStartTile) { this->startTile = newStartTile; }

int Room::getWorldWidth() { return worldWidth; }

void Room::setWorldWidth(int newVal) { worldWidth = newVal; }

int Room::getWorldHeight() { return worldHeight; }

void Room::setWorldHeight(int newVal) { worldHeight = newVal; }

int Room::getWorldTileSize() { return getLayer(ROOM_TILES).as<TilesLayer>().getWorldTileSize(); }

bool Room::isWorldPosValid(IVector tilePos) {
	return tilePos.valid() && tilePos.x <= worldWidth && tilePos.y <= worldHeight;
}

CollisionsContainer &Room::getCollisions() const { return *this->collisions; }

InteractablesContainer &Room::getInteractables() const { return *this->interactables; }

PropsContainer &Room::getProps() const { return *this->props; }

ActorContainer &Room::getActors() { return *this->actors; }

std::array<std::unique_ptr<RoomLayer>, 4> &Room::getRoomLayers() { return roomLayers; }

RoomLayer &Room::getLayer(RoomLayerId id) { return *roomLayers[id]; }
