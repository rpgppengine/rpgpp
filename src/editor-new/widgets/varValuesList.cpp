#include "widgets/varValuesList.hpp"

#include <memory>

#include "editor.hpp"
#include "edui/container.hpp"
#include "edui/gui.hpp"
#include "edui/label.hpp"

using namespace editor;

VarValuesList::VarValuesList() {}

void VarValuesList::addItem(const std::string &title, ElementProperty &prop) {
	auto container = std::make_shared<edui::Container>();
	container->render->border = 0;
	container->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(container);

	auto label = std::make_shared<edui::Label>();
	label->render->border = 0;
	label->setSize({0.5, 0}, {1, 0});
	container->add(label);

	auto valueText = std::make_shared<edui::Label>();
	valueText->setPosition({0.5, 0}, {0, 0});
	valueText->setSize({0.5, 0}, {1, 0});
	container->add(valueText);

	label->setText(title);

	std::string typeTitle = Editor::getInstance().getResources().getVarValueFactory().getTitle(prop);
	valueText->setText(typeTitle);
}
