#ifndef _EDITOR_WIDGETS_WINDOWS_TEXTFINDWINDOW_H
#define _EDITOR_WIDGETS_WINDOWS_TEXTFINDWINDOW_H

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

#include "edui/childWindow.hpp"
#include "edui/signal.hpp"
#include "edui/textBox.hpp"
namespace editor {
struct TextFindWindow : public edui::ChildWindow {
	edui::SignalT<size_t> onFindNext;
	edui::SignalT<size_t> onFindPrevious;
	edui::SignalT<size_t> onReplace;
	edui::Signal onReplaceAll;

	size_t start = 0;

	TextFindWindow();
	void onAdded() override;

	std::string getFindInput();
	std::string getReplaceInput();

private:
	std::shared_ptr<edui::TextBox> findTextBox;
	std::shared_ptr<edui::TextBox> replaceTextBox;
};
}  // namespace editor

#endif
