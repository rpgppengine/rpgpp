#ifndef _EDITOR_WIDGETS_LAYERPANEL_ROOMLAYERPANEL_H
#define _EDITOR_WIDGETS_LAYERPANEL_ROOMLAYERPANEL_H

#include <memory>

#include "basicTypes.hpp"
#include "edui/childWindow.hpp"
#include "edui/signal.hpp"
#include "edui/verticalContainer.hpp"
#include "room.hpp"
#include "roomtypes.hpp"
#include "widgets/roomToolbar.hpp"
namespace editor {
struct RoomLayerPanel : public edui::ChildWindow {
	edui::SignalT<RoomLayerObjVariant> onSubmit;

	Room *room = nullptr;

	RoomLayerPanel();

	void showTool(RoomTool tool);
	virtual RoomLayerObjVariant getVariant() { return {}; }
	virtual void setVariant(const RoomLayerObjVariant &var, bool filled) {}
	virtual void drawVar(IVector pos) {}

protected:
	std::shared_ptr<edui::VerticalContainer> layout;

	virtual void place() {};
	virtual void edit() {};
};
}  // namespace editor

#endif
