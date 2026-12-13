#ifndef _EDITOR_WIDGETS_FILEPANELS_INTERACTABLEPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_INTERACTABLEPANEL_H

#include <memory>

#include "sol/table.hpp"
#include "widgets/filePanels/propertyFilePanel.hpp"
#include "widgets/varValuesList.hpp"
namespace editor {
enum InteractableProperty { INTERACTABLE_DISPLAYNAME = 1, INTERACTABLE_ONTOUCH, INTERACTABLE_SCRIPT };

class InteractablePanel : public PropertyFilePanel {
public:
	InteractablePanel();

	void init() override;
	void refresh() override;

private:
	const int PROPERTIES_WIDTH = 350;
	std::shared_ptr<VarValuesList> propsList;

	void refreshScriptProps(sol::table &table);
};
}  // namespace editor

#endif
