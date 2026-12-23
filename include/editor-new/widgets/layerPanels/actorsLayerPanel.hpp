#ifndef _EDITOR_WIDGETS_LAYERPANELS_ACTORSLAYERPANEL_H
#define _EDITOR_WIDGETS_LAYERPANELS_ACTORSLAYERPANEL_H

#include "roomtypes.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/resourceInput.hpp"
namespace editor {
struct ActorsLayerPanel : public RoomLayerPanel {
	ActorsLayerPanel();

	RoomLayerObjVariant getVariant() override;
	void setVariant(const RoomLayerObjVariant &var, bool filled) override;
	void drawVar(IVector pos) override;

protected:
	void place() override;
	void edit() override;

private:
	std::shared_ptr<ResourceInput> resourceInput = nullptr;
	std::shared_ptr<PropertyList> propsList = nullptr;

	ActorInRoomBin bin;
	Actor actor;

	void setupActor();
};
}  // namespace editor

#endif
