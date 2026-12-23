#include "prop.hpp"

#include <raylib.h>

#include <fstream>
#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>

#include "basicTypes.hpp"
#include "cereal/archives/json.hpp"
#include "game.hpp"
#include "gamedata.hpp"
#include "interactable.hpp"
#include "resource.hpp"
#include "tilemap.hpp"

using json = nlohmann::json;

Prop::Prop()
	: Resource(RPGPP_RESOURCE_PROP), worldPos(Vector2{}), tilePos(Vector2{}), atlasRect(), texture(), collisionRect() {}

void Prop::afterLoad() {
	Image img = Game::getResources().getUnpacker().loadImage(imagePath);
	this->texture = LoadTextureFromImage(img);
	UnloadImage(img);

	if (hasInteractable) return;

	setInteractablePath(interactablePath);

	bool valid = false;
	auto inter = Game::getResources().getUnpacker().loadT<Interactable>(interactablePath, valid);
	if (valid) {
		interactable = inter;
		interactable.afterLoad();
		interactable.setProperties(propsToSet);
		hasInteractable = true;
	}
}

void Prop::loadFile() {
	this->texture = LoadTexture(imagePath.c_str());

	if (FileExists(interactablePath.c_str())) {
		bool valid = false;
		auto inter = deserializeResource<Interactable>(interactablePath, valid);
		inter.fullFilePath = interactablePath;
		if (valid) {
			interactable = inter;
			interactable.loadFile();
			interactable.setProperties(propsToSet);
			hasInteractable = true;
		}
	}
}

Prop::Prop(const std::string &filePath) : Prop() {
	/*
	this->sourcePath = filePath;
	this->worldPos = Vector2{0, 0};
	this->tilePos = Vector2{0, 0};

	char *jsonString = LoadFileText(filePath.c_str());
	json json = json::parse(jsonString);
	std::vector<int> atlasRectVec = json.at("atlas_rect");
	if (atlasRectVec.size() != 4) {
		throw std::runtime_error("Not enough items in atlas_rect.");
	}
	this->atlasRect = Rectangle{static_cast<float>(atlasRectVec[0]), static_cast<float>(atlasRectVec[1]),
								static_cast<float>(atlasRectVec[2]), static_cast<float>(atlasRectVec[3])};

	std::vector<int> collisionRectVec = json.at("collision_rect");
	if (collisionRectVec.size() != 4) {
		throw std::runtime_error("Not enough items in collision_rect.");
	}
	this->collisionRect = Rectangle{static_cast<float>(collisionRectVec[0]), static_cast<float>(collisionRectVec[1]),
									static_cast<float>(collisionRectVec[2]), static_cast<float>(collisionRectVec[3])};

	this->imagePath = json.at("image");
	this->texture = LoadTexture(imagePath.c_str());

	this->hasInteractable = static_cast<bool>(json.at("has_interactable"));

	this->interactable = std::make_unique<Interactable>();
	if (hasInteractable) {
		std::string intType = json.at("interactable_type");
		this->interactable = std::make_unique<Interactable>(intType, tilePos, _RPGPP_TILESIZE);
	}
	UnloadFileText(jsonString);
	*/
}

Prop::Prop(Rectangle atlasRect, Vector2 worldPos) : Prop() {
	this->sourcePath = "";
	this->atlasRect = atlasRect;
	this->worldPos = worldPos;
	this->tilePos = Vector2{worldPos.x / 16.0f, worldPos.y / 16.0f};
	this->collisionRect = Rectangle{0, 0, 16, 16};
	this->hasInteractable = false;
}

Prop::Prop(PropBin bin) : Prop() {
	/*
	this->sourcePath = bin.name;
	this->worldPos = Vector2{0, 0};
	this->tilePos = Vector2{0, 0};
	this->atlasRect = Rectangle{static_cast<float>(bin.atlasRect.x), static_cast<float>(bin.atlasRect.y),
								static_cast<float>(bin.atlasRect.width), static_cast<float>(bin.atlasRect.height)};
	this->collisionRect =
		Rectangle{static_cast<float>(bin.collisionRect.x), static_cast<float>(bin.collisionRect.y),
				  static_cast<float>(bin.collisionRect.width), static_cast<float>(bin.collisionRect.height)};

	ImageBin imgBin = Game::getBin().images.at(GetFileName(bin.imagePath.c_str()));
	Image img = LoadImageFromMemory(GetFileExtension(bin.imagePath.c_str()), imgBin.data.data(), imgBin.dataSize);
	setTexture(LoadTextureFromImage(img));
	UnloadImage(img);

	this->hasInteractable = bin.hasInteractable;
	this->interactable = std::make_unique<Interactable>();
	if (hasInteractable) {
		this->interactable = std::make_unique<Interactable>(bin.intType, tilePos, _RPGPP_TILESIZE);
	}
	*/
}

std::string Prop::getSourcePath() const { return sourcePath; }

void Prop::setTexture(Texture2D texture) { this->texture = texture; }

Texture2D Prop::getTexture() const { return texture; }

void Prop::setTextureFromPath(const ImageRef &imagePath) { this->imagePath = imagePath.path; }

ImageRef Prop::getTexturePath() const { return this->imagePath; }

void Prop::setCollisionRect(Rectangle collisionRect) { this->collisionRect = collisionRect; }

void Prop::setWorldTilePos(Vector2 worldPos, int tileSize) {
	this->worldPos = Vector2{worldPos.x * tileSize, worldPos.y * tileSize};
	this->tilePos = worldPos;
}

void Prop::setWorldPos(Vector2 world_pos_to_set) { this->worldPos = world_pos_to_set; }

Vector2 Prop::getWorldPos() const { return worldPos; }

Vector2 Prop::getWorldTilePos() const { return tilePos; }

void Prop::setAtlasRect(Rectangle atlas_rect_to_set) { this->atlasRect = atlas_rect_to_set; }

Rectangle Prop::getAtlasRect() const { return atlasRect; }

Rectangle Prop::getCollisionRect() const { return collisionRect; }

Rectangle Prop::getWorldCollisionRect() const {
	return Rectangle{worldPos.x + (collisionRect.x * RPGPP_DRAW_MULTIPLIER),
					 worldPos.y + (collisionRect.y * RPGPP_DRAW_MULTIPLIER),
					 collisionRect.width * RPGPP_DRAW_MULTIPLIER, collisionRect.height * RPGPP_DRAW_MULTIPLIER};
}

Vector2 Prop::getCollisionCenter() const {
	Rectangle rect = getWorldCollisionRect();
	return Vector2{rect.x + (rect.width / 2), rect.y + (rect.height / 2)};
}

void Prop::setOnTouch(bool val) { this->onTouch = val; }

bool Prop::isOnTouch() const { return onTouch; }

bool Prop::getHasInteractable() const { return hasInteractable; }
void Prop::setHasInteractable(bool value) { this->hasInteractable = value; }

Interactable &Prop::getInteractable() { return interactable; }

void Prop::setInteractablePath(const std::string &inter) {
	this->interactablePath = inter;
	this->hasInteractable = !inter.empty();
}

std::string Prop::getInteractablePath() const { return interactablePath; }

void Prop::setInteractableRef(const InteractableRef &inter) { setInteractablePath(inter.path); }

InteractableRef Prop::getInteractableRef() { return interactablePath; }

void Prop::preloadProps(std::map<std::string, ElementProperty> &map) { this->propsToSet = map; }

Rectangle Prop::getRect() const {
	Rectangle res = {worldPos.x, worldPos.y, atlasRect.width * RPGPP_DRAW_MULTIPLIER,
					 atlasRect.height * RPGPP_DRAW_MULTIPLIER};
	return res;
}

void Prop::draw() const {
	Rectangle dest = getRect();
	DrawTexturePro(texture, atlasRect, dest, Vector2{0, 0}, 0.0f, Fade(WHITE, alpha));

	bool debugDraw = false;
	if (Game::isUsingBin()) {
		debugDraw = Game::getBin().gameSet.debugDraw;
	}

	if (debugDraw) {
		DrawRectangleRec(getWorldCollisionRect(), Fade(RED, 0.5f));
	}
}
