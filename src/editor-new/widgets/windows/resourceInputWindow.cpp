#include "widgets/windows/resourceInputWindow.hpp"

#include <cstddef>
#include <memory>

#include "editor.hpp"
#include "edui/childWindow.hpp"
#include "edui/gui.hpp"
#include "edui/iconTextButton.hpp"
#include "edui/textBox.hpp"
#include "edui/toggleButton.hpp"
#include "edui/verticalContainer.hpp"
#include "raylib.h"
#include "services/interface.hpp"
#include "utils/editorConsts.hpp"

using namespace editor;

ResourceInputWindow::ResourceInputWindow() {
	setSize({0, EDITOR_CHILD_WINDOW_WIDTH}, {0, EDITOR_CHILD_WINDOW_HEIGHT});
	centerLayout();
	setText("");

	searchInput = std::make_shared<edui::TextBox>();
	searchInput->setText("");
	searchInput->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	searchInput->onUnfocused.connect([this] {
		auto search = searchInput->getValue();
		populate(search);
	});
	add(searchInput);

	layout = std::make_shared<edui::VerticalContainer>();
	layout->setPosition({0, 0}, {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	layout->setSize({1, 0}, {1, -(edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)});
	add(layout);

	getOkButton().onClicked.connect([this] {
		if (!chosenPath.empty()) {
			onConfirmed.invoke(chosenPath);
		}
	});
}

void ResourceInputWindow::keyPressed(KeyboardKey key, edui::KeyModifier mod, bool held) {
	edui::ChildWindow::keyPressed(key, mod, held);

	if (key == KEY_ENTER) {
		if (searchInput != nullptr) {
			if (!searchInput->isFocused) {
				if (!chosenPath.empty()) {
					onConfirmed.invoke(chosenPath);
				}
				markDelete();
			}
		}
	}
}

void ResourceInputWindow::setType(RPGPP_RESOURCE resType) {
	this->resourceType = resType;
	populate("");
}

void ResourceInputWindow::focusSearch() {
	if (searchInput != nullptr) {
		Editor::getInstance().getInterface().getEdui().focusWidget(searchInput);
	}
}

void ResourceInputWindow::addItem(int iconId, const std::filesystem::path &path) {
	int size = layout->widgets.size();

	auto item = std::make_shared<edui::ToggleButton>();
	item->referId = size;
	item->render->border = 0;
	item->iconId = iconId;
	item->setText(path.filename().string());
	item->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	layout->add(item);

	if (chosenPath == path) {
		item->setActive();
		previous = item;
	} else {
		item->setInactive();
	}

	std::weak_ptr<edui::ToggleButton> weakItem = item;
	item->onToggled.connect([this, path, size](bool val) {
		if (val) {
			if (auto sharedPrevious = previous.lock()) {
				if (sharedPrevious != nullptr) {
					sharedPrevious->as<edui::ToggleButton>().setInactive();
					sharedPrevious->as<edui::ToggleButton>().unfocused();
				}
			}

			selected = true;
			chosenPath = path;
			previous = layout->widgets[size];
		}
	});
}

void ResourceInputWindow::populate(const std::string &search) {
	if (layout == nullptr) return;

	auto &resources = Editor::getInstance().getResources();
	auto &project = resources.getProject();
	auto &typeFactory = resources.getTypes();

	std::string typeTitle = typeFactory.getTitle(resourceType);
	auto &cat = typeFactory.getCategory(typeTitle);
	auto paths = typeFactory.findAllOfType(project.getBasePath(), typeTitle);

	layout->deleteChildren();
	if (paths.empty()) return;

	if (search.empty()) {
		for (auto &path : paths) {
			addItem(cat.iconId, path);
		}
	} else {
		for (auto &path : paths) {
			int find = TextFindIndex(path.filename().string().c_str(), search.c_str());
			if (find > -1) {
				addItem(cat.iconId, path);
			}
		}
	}
}
