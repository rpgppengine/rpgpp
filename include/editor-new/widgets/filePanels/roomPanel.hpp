#ifndef _EDITOR_WIDGETS_FILEPANELS_ROOMPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_ROOMPANEL_H

#include <memory>

#include "widgets/filePanels/propertyFilePanel.hpp"
#include "widgets/worldView/roomCanvas.hpp"

namespace editor {
enum RoomProperty { ROOM_WIDTH = 1, ROOM_HEIGHT, ROOM_MUSICSOURCE };

class RoomPanel : public PropertyFilePanel {
public:
	RoomPanel();

	void init() override;
	void refresh() override;

private:
	const int PROPERTIES_WIDTH = 350;

	std::shared_ptr<RoomCanvas> canvas;
};
}  // namespace editor

#endif
