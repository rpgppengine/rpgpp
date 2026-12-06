#include "edui/dropdownList.hpp"

#include <memory>

#include "edui/button.hpp"
#include "edui/gui.hpp"
#include "edui/helper.hpp"
#include "edui/label.hpp"
#include "edui/verticalContainer.hpp"

using namespace edui;

DropdownList::DropdownList() : VerticalContainer() {
	render = std::make_unique<DropdownListRender>();
	deleteOnOutsideClick = true;
}

void DropdownList::translate() {
	if (!translated) return;
	for (auto &widget : widgets) {
		std::string widgetTranslationId =
			std::string(translationId.c_str()) + '.' + std::string(widget->translationId.c_str());
		std::string widgetText = getTranslation(widgetTranslationId, widget->translationId.c_str());
		widget->as<edui::Button>().setText(widgetText);
	}
}

void DropdownList::addItem(const std::string &item, int scale) {
	auto newButton = std::make_shared<edui::Button>();
	newButton->translationId = item;

	float fontSize = Gui::instance->labelFontSize;

	newButton->setSize({1, 0}, {0, static_cast<int>(EDUI_SECONDARY_HEIGHT)});
	newButton->setText(item);
	newButton->render->padding = 2;
	newButton->render->border = 0;
	newButton->render->as<ButtonRender>().horiAlign = HorizontalAlignment::TEXT_LEFT;
	newButton->render->as<ButtonRender>().vertAlign = VerticalAlignment::TEXT_CENTER;

	int curr = idx;
	newButton->onClicked.connect([this, curr] {
		onValueChanged.invoke(curr);
		if (destroyOnSelect) {
			markDelete();
		} else {
			visible = false;
		}
	});

	idx++;

	add(newButton);
	translate();
}

void DropdownList::deleteChildren() {
	VerticalContainer::deleteChildren();
	idx = 0;
}
