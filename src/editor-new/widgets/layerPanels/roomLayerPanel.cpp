#include "widgets/layerPanels/roomLayerPanel.hpp"

#include <memory>

#include "edui/container.hpp"
#include "edui/label.hpp"
#include "edui/verticalContainer.hpp"
#include "services/interface.hpp"

using namespace editor;

RoomLayerPanel::RoomLayerPanel() {
	hideCloseButton();
	render->padding = 0;

	layout = std::make_shared<edui::VerticalContainer>();
	layout->render->padding = INTERFACE_SPACING;
	layout->render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;
	layout->setSize({1, 0}, {1, 0});
	add(layout);
}

void RoomLayerPanel::showTool(RoomTool tool) {
	for (auto &widget : layout->widgets) {
		widget->visible = false;
		if (widget->isContainer) {
			widget->as<edui::Container>().setVisible(false);
		}
	}

	switch (tool) {
		case TOOL_PLACE:
			place();
			break;
		case TOOL_EDIT:
			edit();
			break;
		default:
			break;
	}
}
