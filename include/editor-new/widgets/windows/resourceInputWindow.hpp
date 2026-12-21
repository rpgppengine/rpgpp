#ifndef _EDITOR_WIDGETS_WINDOWS_RESOURCEINPUTWINDOW_H
#define _EDITOR_WIDGETS_WINDOWS_RESOURCEINPUTWINDOW_H

#include <cstddef>
#include <filesystem>
#include <memory>
#include <string>

#include "edui/confirmDialog.hpp"
#include "edui/signal.hpp"
#include "edui/textBox.hpp"
#include "edui/toggleButton.hpp"
#include "edui/verticalContainer.hpp"
#include "edui/widget.hpp"
#include "resource.hpp"
namespace editor {
struct ResourceInputWindow : public edui::ConfirmDialog {
	edui::SignalT<std::filesystem::path> onConfirmed;

	ResourceInputWindow();

	void keyPressed(KeyboardKey key, edui::KeyModifier mod, bool held = false) override;

	void setType(RPGPP_RESOURCE resType);
	void focusSearch();

private:
	RPGPP_RESOURCE resourceType;
	bool selected = false;
	std::filesystem::path chosenPath;
	std::weak_ptr<edui::Widget> previous;

	std::shared_ptr<edui::TextBox> searchInput = nullptr;
	std::shared_ptr<edui::VerticalContainer> layout = nullptr;

	void addItem(int iconId, const std::filesystem::path &path);
	void populate(const std::string &search);
};
}  // namespace editor

#endif
