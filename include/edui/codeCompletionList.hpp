#ifndef _EDUI_CODECOMPLETIONLIST_H
#define _EDUI_CODECOMPLETIONLIST_H

#include <string>
#include <vector>

#include "signal.hpp"
#include "verticalContainer.hpp"
namespace edui {
struct CodeCompletionList : public VerticalContainer {
	SignalT<int> onItemClicked;

	int maxShownItems = 5;

	CodeCompletionList();
	void leftMouseReleased() override;

	void addItem(const std::string &item);

	int getCurrentId();

	void setCurrentToId(int id);
	void setCurrentToNext();
	void setCurrentToPrevious();

	void deleteChildren() override;

private:
	int size = 0;
	int currentHighlightedItem = 0;
	void calcResize();
};
}  // namespace edui

#endif
