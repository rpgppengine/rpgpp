#ifndef _EDITOR_WIDGETS_LAYERPANEL_ROOMLAYERPANEL_H
#define _EDITOR_WIDGETS_LAYERPANEL_ROOMLAYERPANEL_H

#include <memory>

#include "edui/childWindow.hpp"
#include "edui/verticalContainer.hpp"
namespace editor {
struct RoomLayerPanel : public edui::ChildWindow {
	RoomLayerPanel();

protected:
	std::shared_ptr<edui::VerticalContainer> layout;
};
}  // namespace editor

#endif
