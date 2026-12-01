#ifndef _EDITOR_WIDGETS_WINDOWS_TEXTFINDWINDOW_H
#define _EDITOR_WIDGETS_WINDOWS_TEXTFINDWINDOW_H

#include <cstddef>
#include <memory>
#include <string_view>

#include "edui/childWindow.hpp"
#include "edui/signal.hpp"
#include "edui/textBox.hpp"
namespace editor {
struct TextFindWindow : public edui::ChildWindow {
	edui::SignalT<size_t> onFindNext;
	edui::SignalT<size_t> onFindPrevious;

	size_t start = 0;

	TextFindWindow();
	void onAdded() override;

	std::string getFindInput();

private:
	std::shared_ptr<edui::TextBox> findTextBox;
};
}  // namespace editor

#endif
