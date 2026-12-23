#ifndef _EDITOR_WIDGETS_FILEPANELS_ROOMPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_ROOMPANEL_H

#include <array>
#include <map>
#include <memory>
#include <set>
#include <string>

#include "basicTypes.hpp"
#include "commands/mapModifyCommand.hpp"
#include "edui/dropdown.hpp"
#include "edui/gui.hpp"
#include "edui/widget.hpp"
#include "raylib.h"
#include "roomLayer.hpp"
#include "services/interface.hpp"
#include "widgets/filePanels/propertyFilePanel.hpp"
#include "widgets/layerPanels/tilesLayerPanel.hpp"
#include "widgets/roomLayerPages.hpp"
#include "widgets/roomToolbar.hpp"
#include "widgets/worldView/roomCanvas.hpp"

namespace editor {
enum RoomProperty { ROOM_TILESET = 1, ROOM_WIDTH, ROOM_HEIGHT, ROOM_MUSICSOURCE };

class RoomPanel : public PropertyFilePanel {
public:
	RoomPanel();

	void init() override;
	void refresh() override;

	void keyPressed(KeyboardKey key, edui::KeyModifier mod, bool hold) override;

private:
	const int PROPERTIES_WIDTH = 350;
	const int TOOLBAR_HEIGHT = edui::EDUI_SECONDARY_HEIGHT + (2 * INTERFACE_SPACING);

	std::shared_ptr<RoomCanvas> canvas;
	std::shared_ptr<RoomToolbar> toolbar;
	std::shared_ptr<edui::Dropdown> layerDrop;
	std::shared_ptr<RoomLayerPages> layer;

	std::map<IVector, RoomTileEntry> brushPrevious;

	void handleKey(KeyboardKey key);
	void handleAltKey(KeyboardKey key);
	void onToolChange(RoomTool newTool);
	std::array<std::string, 4> getLayerNames();
	std::unique_ptr<MapModifyCommand> makeCommand(IVector pos, bool &shouldExecute);
	void pushBrushCommand(std::set<IVector> &tiles);
};
}  // namespace editor

#endif
