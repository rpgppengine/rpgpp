#include "editor.hpp"

#include <filesystem>
#include <memory>

#include "raylib.h"
#include "scriptService.hpp"
#include "services/interface.hpp"
#include "services/resources.hpp"

using namespace editor;

Editor *Editor::instance = nullptr;

Editor::Editor() {
	Editor::instance = this;

	initWindow();

	scripts = std::make_unique<ScriptService>(true);
	resources = std::make_unique<Resources>();
	interface = std::make_unique<Interface>();

	resources->getLspClient().start();
}

Editor::~Editor() {}

void Editor::initWindow() {
	InitWindow(EDITOR_WINDOW_WIDTH, EDITOR_WINDOW_HEIGHT, "Editor");

	std::filesystem::path appPath = Editor::getResourcesPath();
	std::string iconImagePath = (appPath / "app-icon.png").string();

	Image iconImage = LoadImage(iconImagePath.c_str());
	SetWindowIcon(iconImage);
	UnloadImage(iconImage);

	SetTargetFPS(EDITOR_FPS);
}

void Editor::run() {
	while (!WindowShouldClose()) {
		update();

		BeginDrawing();
		draw();
		EndDrawing();
	}

	unload();
	CloseWindow();
}

void Editor::update() {
	resources->update();
	interface->update();
}

void Editor::draw() { interface->draw(); }

void Editor::unload() { interface->unload(); }

std::filesystem::path Editor::getResourcesPath() {
	std::filesystem::path baseDir = GetApplicationDirectory();
#ifdef __APPLE__
	baseDir = baseDir.parent_path();
	baseDir = baseDir.parent_path();
	baseDir /= "Resources";
#endif

	if (!std::filesystem::exists(baseDir)) {
		baseDir = GetApplicationDirectory();
	}

	std::filesystem::path resourcesDir = baseDir / "resources";

	return resourcesDir;
}

ScriptService &Editor::getScripts() { return *scripts; }

Interface &Editor::getInterface() { return *interface; }

Resources &Editor::getResources() { return *resources; }

Editor &Editor::getInstance() { return *Editor::instance; }
