#include "widgets/layerPanels/actorsLayerPanel.hpp"

#include "resource.hpp"
#include "roomtypes.hpp"

using namespace editor;

ActorsLayerPanel::ActorsLayerPanel() {
	resourceInput = std::make_shared<ResourceInput>();
	resourceInput->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	layout->add(resourceInput);

	resourceInput->setType(RPGPP_RESOURCE_ACTOR);
	resourceInput->onPathChosen.connect([this](std::filesystem::path newPath) { onSubmit.invoke(bin); });

	propsList = std::make_shared<PropertyList>();
	propsList->setSize({1, 0}, {1, -((edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING) * 2)});
	layout->add(propsList);

	propsList->onPropChange.connect([this](std::string title, ElementProperty var) {
		bin.props[title] = var;
		onSubmit.invoke(bin);
	});

	auto path = resourceInput->getPath();
	bin.source = path;
}

RoomLayerObjVariant ActorsLayerPanel::getVariant() { return bin; }

void ActorsLayerPanel::setVariant(const RoomLayerObjVariant &var, bool filled) {
	if (!filled) return;

	this->bin = std::get<ActorInRoomBin>(var);

	resourceInput->setPath(bin.source);

	propsList->clearProps();
	for (auto &entry : bin.props) {
		propsList->addPropertyVar(entry.first, entry.second);
	}
}

void ActorsLayerPanel::drawVar(IVector pos) {}

void ActorsLayerPanel::place() { resourceInput->visible = true; }

void ActorsLayerPanel::edit() {
	resourceInput->visible = true;
	propsList->setVisible(true);
}
