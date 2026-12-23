#include "edui/toggleGroup.hpp"

#include <memory>

#include "edui/horizontalContainer.hpp"
#include "edui/toggleButton.hpp"
#include "raylib.h"
#include "verticalContainer.hpp"

using namespace edui;

ToggleGroup::ToggleGroup() : HorizontalContainer() { render = std::make_unique<edui::ToggleGroupRender>(); }

void ToggleGroup::applyTheme(const mINI::INIStructure &struc) {
	HorizontalContainer::applyTheme(struc);
	for (auto &widget : widgets) {
		widget->as<ToggleButton>().resizeToFit();
	}
}

void ToggleGroup::addItem(const std::string &text, int iconId, const std::string &tooltip) {
	auto newItem = std::make_shared<ToggleButton>();
	newItem->translationId = TextFormat("%s.%s", translationId.c_str(), text.c_str());
	if (!tooltip.empty()) {
		newItem->setTooltipText(tooltip, TextFormat("%s.%s", translationId.c_str(), tooltip.c_str()));
	}
	newItem->iconId = iconId;
	newItem->setText(text);
	newItem->resizeToFit();
	newItem->eventLock = true;

	int size = widgets.size();
	newItem->onClicked.connect([this, size] {
		toggleItem(size);
		onToggled.invoke(size);
	});

	add(newItem);
}

void ToggleGroup::toggleItem(int index) {
	if (auto sharedActive = activeItem.lock()) {
		if (sharedActive != nullptr) {
			sharedActive->as<ToggleButton>().setInactive();
			sharedActive->unfocused();
		}
	}

	widgets[index]->as<ToggleButton>().setActive();
	widgets[index]->unfocused();
	activeItem = widgets[index];
}

void ToggleGroup::setWidthFit() {
	int totalWidth = 0;
	for (auto &widget : widgets) {
		totalWidth += widget->layout.width.offset;
	}
	totalWidth += ((widgets.size() - 1) * render->as<VerticalContainerRender>().space);
	totalWidth += render->padding * 2;

	layout.width.offset = totalWidth;
}
