#include "services/resources.hpp"

#include <filesystem>
#include <stdexcept>

#include "editor.hpp"
#include "edui/fileChooser.hpp"
#include "edui/gui.hpp"
#include "raylib.h"
#include "services/interface.hpp"
#include "utils/lspClient.hpp"
#include "utils/recentProjects.hpp"
#include "utils/resourceTypeManager.hpp"
#include "utils/variantPropertyFactory.hpp"
#include "varValueFactory.hpp"
#include "widgets/windows/newProjectWindow.hpp"

using namespace editor;

Resources::Resources() { loadResources(); }

void Resources::update() { openedProject.update(); }

void Resources::unload() {
	lspClient.unload();

	for (auto &[title, font] : fonts) {
		if (IsFontValid(font)) {
			UnloadFont(font);
		}
	}
	for (auto &[title, texture] : textures) {
		if (IsTextureValid(texture)) {
			UnloadTexture(texture);
		}
	}
}

void Resources::loadResources() {
	std::filesystem::path editorBase = Editor::getInstance().getResourcesPath().parent_path();
	editorBase /= "game";
	interpreterPath = editorBase.string();

	auto files = LoadDirectoryFilesEx(Editor::getInstance().getResourcesPath().c_str(), ".ttf;.otf;.png;.jpg", false);
	for (int i = 0; i < files.count; i++) {
		std::string title = GetFileName(files.paths[i]);
		if (IsFileExtension(files.paths[i], ".ttf") || IsFileExtension(files.paths[i], ".otf")) {
			loadFont(title, files.paths[i]);
		}
		if (IsFileExtension(files.paths[i], ".png") || IsFileExtension(files.paths[i], ".jpg")) {
			loadTexture(title, files.paths[i]);
		}
	}

	UnloadDirectoryFiles(files);
}

void Resources::loadFont(const std::string &title, const std::string &path) {
	auto font = LoadFont(path.c_str());
	fonts.emplace(title, font);
}

void Resources::loadTexture(const std::string &title, const std::string &path) {
	auto texture = LoadTexture(path.c_str());
	textures.emplace(title, texture);
}

Texture Resources::getTexture(const std::string &title) {
	if (textures.count(title) == 0) {
		throw std::runtime_error("Such texture does not exist: " + title);
	}
	return textures.at(title);
}

Font Resources::getFont(const std::string &title) { return fonts.at(title); }

std::string Resources::getInterpreterPath() { return interpreterPath; }

Project &Resources::getProject() { return openedProject; }

RecentProjects &Resources::getRecentProjects() { return recentProjects; }

ResourceTypeManager &Resources::getTypes() { return typeManager; }

VariantPropertyFactory &Resources::getVariantFactory() { return variantFactory; }

LspClient &Resources::getLspClient() { return lspClient; }

VarValueFactory &Resources::getVarValueFactory() { return varValueFactory; }

void Resources::onNewProject() {
	auto window = std::make_shared<NewProjectWindow>();
	Editor::getInstance().getInterface().getEdui().add(window, INTERFACE_DIALOG_LAYER);
	Editor::getInstance().getInterface().getEdui().deferFlag = true;
}

void Resources::onOpenProject() {
	auto fileDialog = std::make_shared<edui::FileChooser>();
	fileDialog->centerLayout();
	fileDialog->addCategory("RPG++ Project", {".rpgpp"}, ICON_PRIORITY);

	fileDialog->onFileChosen.connect([](std::string filePath) {
		if (FileExists(filePath.c_str())) {
			Editor::getInstance().getResources().getProject().openFromPath(filePath);
		}
	});

	Editor::getInstance().getInterface().showTopWindow(fileDialog);
	Editor::getInstance().getInterface().getEdui().deferFlag = true;
}

bool Resources::fileClipboardAvailable() { return hasFileClipboard; }

void Resources::setFileClipboard(const std::string &filePath) {
	this->filePathClipboard = filePath;
	this->hasFileClipboard = true;
}

std::string Resources::getFileClipboard() { return filePathClipboard; }
