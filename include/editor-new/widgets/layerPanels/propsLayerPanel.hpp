#ifndef _EDITOR_WIDGETS_LAYERPANELS_PROPSLAYER_H
#define _EDITOR_WIDGETS_LAYERPANELS_PROPSLAYER_H

#include <cstddef>
#include <map>
#include <memory>
#include <string>

#include "basicTypes.hpp"
#include "edui/container.hpp"
#include "edui/label.hpp"
#include "interactable.hpp"
#include "roomtypes.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/resourceInput.hpp"
#include "widgets/values/boolValue.hpp"

namespace editor {
struct PropsLayerPanel : public RoomLayerPanel {
	PropsLayerPanel();

	RoomLayerObjVariant getVariant() override;
	void setVariant(const RoomLayerObjVariant &var, bool filled) override;
	void drawVar(IVector pos) override;

protected:
	void place() override;
	void edit() override;

private:
	std::shared_ptr<ResourceInput> resourceInput = nullptr;
	std::shared_ptr<edui::Container> onTouchContainer = nullptr;
	std::shared_ptr<BoolValue> onTouchValue = nullptr;
	std::shared_ptr<edui::Label> onTouchLabel = nullptr;
	std::shared_ptr<PropertyList> propsList = nullptr;

	PropInRoomBin bin;
	Prop prop;

	void setupState(bool toProp = false);
	void setupInteractableProps(Interactable &inter);
	void refreshScriptProps(std::map<std::string, ElementProperty> &map);
	void binToProp();
};
}  // namespace editor

#endif
