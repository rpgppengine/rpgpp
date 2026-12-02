#include "widgets/windows/textFindWindow.hpp"

#include <memory>
#include <string>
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

	translationId = "Windows.FindAndReplace";

	findTextBox = std::make_shared<edui::TextBox>();
	findTextBox->setSize({1, 2 * -(edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)}, {0, edui::EDUI_SECONDARY_HEIGHT});
	findTextBox->setText("");
	add(findTextBox);

	findTextBox->onValueChanged.connect([this](std::string a, std::string b) { this->start = 0; });

	auto previousButton = std::make_shared<edui::IconButton>();
	previousButton->setTooltip("Find Previous", "Windows.FindAndReplace.FindPrevious");
	previousButton->iconId = ICON_ARROW_LEFT;
	previousButton->setPosition({1, (2 * -(edui::EDUI_SECONDARY_HEIGHT)) - INTERFACE_SPACING}, {0, 0});
	previousButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(previousButton);

	previousButton->onClicked.connect([this] { onFindPrevious.invoke(start - findTextBox->getValue().size()); });

	auto nextButton = std::make_shared<edui::IconButton>();
	nextButton->setTooltip("Find Next", "Windows.FindAndReplace.FindNext");
	nextButton->iconId = ICON_ARROW_RIGHT;
	nextButton->setPosition({1, -(edui::EDUI_SECONDARY_HEIGHT)}, {0, 0});
	nextButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(nextButton);

	nextButton->onClicked.connect([this] { onFindNext.invoke(start); });

	replaceTextBox = std::make_shared<edui::TextBox>();
	replaceTextBox->setPosition({0, 0}, {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	replaceTextBox->setSize({1, 2 * -(edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING)},
							{0, edui::EDUI_SECONDARY_HEIGHT});
	replaceTextBox->setText("");
	add(replaceTextBox);

	auto replaceButton = std::make_shared<edui::IconButton>();
	replaceButton->setTooltip("Replace Next", "Windows.FindAndReplace.ReplaceNext");
	replaceButton->iconId = ICON_REPLACE;
	replaceButton->setPosition({1, (2 * -(edui::EDUI_SECONDARY_HEIGHT)) - INTERFACE_SPACING},
							   {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	replaceButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(replaceButton);

	replaceButton->onClicked.connect([this] { onReplace.invoke(start); });

	auto replaceAllButton = std::make_shared<edui::IconButton>();
	replaceAllButton->setTooltip("Replace All", "Windows.FindAndReplace.ReplaceAll");
	replaceAllButton->iconId = ICON_REPLACE_ALL;
	replaceAllButton->setPosition({1, -(edui::EDUI_SECONDARY_HEIGHT)},
								  {0, edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING});
	replaceAllButton->setSize({0, edui::EDUI_SECONDARY_HEIGHT}, {0, edui::EDUI_SECONDARY_HEIGHT});
	add(replaceAllButton);

	replaceAllButton->onClicked.connect([this] { onReplaceAll.invoke(); });
}

void TextFindWindow::onAdded() {
	edui::ChildWindow::onAdded();
	Editor::getInstance().getInterface().getEdui().focusWidget(findTextBox);
}

std::string TextFindWindow::getFindInput() { return findTextBox->getValue(); }

std::string TextFindWindow::getReplaceInput() { return replaceTextBox->getValue(); }
