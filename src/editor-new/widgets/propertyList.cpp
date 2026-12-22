#include "widgets/propertyList.hpp"

#include <memory>
#include <type_traits>
#include <variant>

#include "editor.hpp"
#include "edui/button.hpp"
#include "edui/childWindow.hpp"
#include "edui/container.hpp"
#include "edui/gui.hpp"
#include "edui/label.hpp"
#include "edui/verticalContainer.hpp"
#include "services/interface.hpp"
#include "widgets/values/valuewidget.hpp"

using namespace editor;

PropertyList::PropertyList() : edui::ChildWindow() {
	closeButtonPtr->visible = false;
	this->render->padding = 0;

	content = std::make_shared<edui::VerticalContainer>();
	content->render->padding = INTERFACE_SPACING;
	content->render->border = 0;
	content->render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;
	content->setSize({1, 0}, {1, 0});
	add(content);
}

std::shared_ptr<ValueWidget> PropertyList::addPropertyVar(const std::string &title, ElementProperty &prop,
														  int referId) {
	std::shared_ptr<ValueWidget> widget;
	std::visit(
		[this, title, prop, &widget](auto &&arg) {
			using T = std::decay_t<decltype(arg)>;
			widget = addProperty(title, std::get<T>(prop));
		},
		prop);
	return widget;
}

std::shared_ptr<ValueWidget> PropertyList::getProperty(int referId) {
	std::shared_ptr<ValueWidget> result = nullptr;
	auto container = content->getWidgetById(referId);
	if (container != nullptr) {
		if (container->isContainer) {
			auto valueWidget = container->as<edui::Container>().getWidgetById(referId);
			result = std::dynamic_pointer_cast<ValueWidget>(valueWidget);
		}
	}
	return result;
}

std::shared_ptr<edui::Button> PropertyList::addButton(const std::string &title) {
	auto button = std::make_shared<edui::Button>();
	button->translationId = TextFormat("%s.%s", translationId.c_str(), title.c_str());
	button->render->as<edui::ButtonRender>().horiAlign = edui::HorizontalAlignment::TEXT_MIDDLE;
	button->render->as<edui::ButtonRender>().vertAlign = edui::VerticalAlignment::TEXT_CENTER;
	button->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	content->add(button);

	return button;
}

void PropertyList::clearProps() { content->deleteChildren(); }
