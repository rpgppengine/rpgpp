#include "widgets/resourceInput.hpp"

#include <filesystem>
#include <memory>

#include "editor.hpp"
#include "edui/iconTextButton.hpp"
#include "icons.hpp"
#include "widgets/windows/resourceInputWindow.hpp"

using namespace editor;

ResourceInput::ResourceInput() { iconId = ICON_NONE; }

void ResourceInput::leftMouseClicked() {
	edui::IconTextButton::leftMouseClicked();

	if (!hasType) return;

	auto window = std::make_shared<ResourceInputWindow>();
	window->setType(resourceType);
	Editor::getInstance().getInterface().showTopWindow(window);
	Editor::getInstance().getInterface().getEdui().addKeyEvent(window);

	window->onConfirmed.connect([this](std::filesystem::path path) {
		setPath(path);
		onPathChosen.invoke(getPath());
	});

	weakWindow = window;
}

void ResourceInput::leftMouseReleased() {
	if (auto sharedWindow = weakWindow.lock()) {
		sharedWindow->focusSearch();
	}
}

void ResourceInput::setType(RPGPP_RESOURCE resType) {
	this->resourceType = resType;
	this->hasType = true;

	auto &resources = Editor::getInstance().getResources();
	auto &project = resources.getProject();
	auto &typeFactory = resources.getTypes();

	std::string typeTitle = typeFactory.getTitle(resType);
	auto &cat = typeFactory.getCategory(typeTitle);

	iconId = cat.iconId;

	auto paths = typeFactory.findAllOfType(project.getBasePath(), typeTitle);
	if (!paths.empty()) {
		setPath(paths.front());
	} else {
		setText("");
	}
}

void ResourceInput::setPath(const std::filesystem::path &path) {
	this->chosenPath = path;
	setText(path.filename());
}

std::filesystem::path ResourceInput::getPath() {
	auto &resources = Editor::getInstance().getResources();
	auto &project = resources.getProject();
	return std::filesystem::relative(chosenPath, project.getBasePath());
}

std::filesystem::path ResourceInput::getFullPath() { return chosenPath; }
