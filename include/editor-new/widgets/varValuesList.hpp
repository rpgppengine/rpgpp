#ifndef _EDITOR_WIDGETS_VARVALUESLIST_H
#define _EDITOR_WIDGETS_VARVALUESLIST_H

#include <string>

#include "basicTypes.hpp"
#include "edui/verticalContainer.hpp"
namespace editor {
struct VarValuesList : public edui::VerticalContainer {
	VarValuesList();
	void addItem(const std::string &title, ElementProperty &prop);
};
}  // namespace editor

#endif
