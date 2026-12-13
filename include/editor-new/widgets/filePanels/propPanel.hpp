#ifndef _EDITOR_WIDGETS_FILEPANELS_PROPPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_PROPPANEL_H

#include "widgets/filePanels/propertyFilePanel.hpp"
namespace editor {
enum PropProperty { PROP_IMAGE = 1, PROP_ATLASRECT, PROP_COLLISIONRECT, PROP_INTERACTABLE };

class PropPanel : public PropertyFilePanel {
public:
	PropPanel();

	void init() override;

private:
	const int PROPERTIES_WIDTH = 350;

	void showAtlasRectDialog();
};
}  // namespace editor

#endif
