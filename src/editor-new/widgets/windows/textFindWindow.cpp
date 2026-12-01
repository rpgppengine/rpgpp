#include "widgets/windows/textFindWindow.hpp"

#include <memory>
#include <string_view>

#include "editor.hpp"
#include "edui/childWindow.hpp"
#include "edui/gui.hpp"
#include "edui/iconButton.hpp"
#include "edui/textBox.hpp"
#include "icons.hpp"
#include "services/interface.hpp"

using namespace editor;

TextFindWindow::TextFindWindow() {
	deleteOnOutsideClick = true;
	draggable = false;

	translationId = "Windows.Find";

	findTextBox = std::make_shared<edui::TextBox>();
	findTextBox->setSize({1, 2 * -(edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)}, {0, edui::EDUI_SECONDARY_HEIGHT});
	findTextBox->setText("");
	add(findTextBox);

	findTextBox->onValueChanged.connect([this](std::string a, std::string b) { this->start = 0; });

	auto previousButton = std::make_shared<edui::IconButton>();
	previousButton->iconId = ICON_ARROW_LEFT;
	previousButton->setPosition({1, (2 * -(edui::EDUI_SECONDARY_HEIGHT)) - INTERFACE_SPACING}, {0, 0});
	previousButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(previousButton);

	previousButton->onClicked.connect([this] { onFindPrevious.invoke(start - findTextBox->getValue().size()); });

	auto nextButton = std::make_shared<edui::IconButton>();
	nextButton->iconId = ICON_ARROW_RIGHT;
	nextButton->setPosition({1, -(edui::EDUI_SECONDARY_HEIGHT)}, {0, 0});
	nextButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(nextButton);

	nextButton->onClicked.connect([this] { onFindNext.invoke(start); });
}

void TextFindWindow::onAdded() {
	edui::ChildWindow::onAdded();
	Editor::getInstance().getInterface().getEdui().focusWidget(findTextBox);
}

std::string TextFindWindow::getFindInput() { return findTextBox->getValue(); }
