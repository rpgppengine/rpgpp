#include "codeCompletionList.hpp"

#include <algorithm>
#include <memory>

#include "dropdownList.hpp"
#include "gui.hpp"
#include "toggleButton.hpp"
#include "verticalContainer.hpp"

using namespace edui;

CodeCompletionList::CodeCompletionList() { this->render = std::make_unique<DropdownListRender>(); }

void CodeCompletionList::leftMouseReleased() { scrollbar->leftMouseReleased(); }

void CodeCompletionList::addItem(const std::string &item) {
	auto newButton = std::make_shared<ToggleButton>();
	newButton->tooltipOnOverflow = false;

	int currentId = size;
	newButton->referId = currentId;
	newButton->setText(item);

	newButton->setSize({1, 0}, {0, EDUI_SECONDARY_HEIGHT});

	newButton->render->padding = 2;
	newButton->render->border = 0;
	newButton->render->as<ToggleButtonRender>().horiAlign = HorizontalAlignment::TEXT_LEFT;
	newButton->render->as<ToggleButtonRender>().vertAlign = VerticalAlignment::TEXT_CENTER;

	add(newButton);

	newButton->onClicked.connect([this, currentId] {
		onItemClicked.invoke(currentId);
		this->visible = false;
	});

	if (size == 0) {
		newButton->toggle();
	}

	newButton->unfocused();
	size++;
	calcResize();
}

void CodeCompletionList::deleteChildren() {
	VerticalContainer::deleteChildren();
	size = 0;
	currentHighlightedItem = 0;
}

int CodeCompletionList::getCurrentId() { return currentHighlightedItem; }

void CodeCompletionList::setCurrentToId(int id) {
	auto &previousButton = getWidgetById(currentHighlightedItem)->as<ToggleButton>();
	previousButton.setInactive();
	previousButton.unfocused();

	auto &nextButton = getWidgetById(id)->as<ToggleButton>();
	nextButton.setActive();
	nextButton.unfocused();

	currentHighlightedItem = id;

	if ((nextButton.rect.y + nextButton.rect.height) > (contentRect.y + contentRect.height)) {
		float diff = (contentRect.y + contentRect.height) - (nextButton.rect.y + nextButton.rect.height);
		scissorY += diff;
		scrollbar->setValue(-scissorY);
	}

	if ((nextButton.rect.y) < (contentRect.y)) {
		float diff = (contentRect.y) - (nextButton.rect.y);
		scissorY += diff;
		scrollbar->setValue(-scissorY);
	}
}

void CodeCompletionList::setCurrentToNext() {
	int nextId = currentHighlightedItem + 1;
	if (nextId >= size) {
		nextId = 0;
	}

	setCurrentToId(nextId);
}

void CodeCompletionList::setCurrentToPrevious() {
	int previousId = currentHighlightedItem - 1;
	if (previousId < 0) {
		previousId = size - 1;
	}

	setCurrentToId(previousId);
}

void CodeCompletionList::calcResize() {
	int n = size > maxShownItems ? maxShownItems : size;
	layout.height.offset = n * EDUI_SECONDARY_HEIGHT;
}
