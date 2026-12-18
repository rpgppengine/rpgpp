#include "widgets/layerPanels/roomLayerPanel.hpp"

#include <memory>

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
