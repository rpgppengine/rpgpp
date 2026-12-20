#ifndef _EDITOR_WIDGETS_LAYERPANELS_COLLISIONSLAYERPANEL_H
#define _EDITOR_WIDGETS_LAYERPANELS_COLLISIONSLAYERPANEL_H

#include "widgets/layerPanels/roomLayerPanel.hpp"
namespace editor {
struct CollisionsLayerPanel : public RoomLayerPanel {
	CollisionsLayerPanel();

	void drawVar(IVector pos) override;
};
}  // namespace editor

#endif
