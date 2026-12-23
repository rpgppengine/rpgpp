#include "widgets/layerPanels/propsLayerPanel.hpp"

#include <filesystem>
#include <map>
#include <memory>
#include <string>

#include "basicTypes.hpp"
#include "edui/gui.hpp"
#include "edui/label.hpp"
#include "gamedata.hpp"
#include "prop.hpp"
#include "resource.hpp"
#include "roomtypes.hpp"
#include "services/interface.hpp"
#include "widgets/propertyList.hpp"
#include "widgets/resourceInput.hpp"
#include "widgets/roomLayerPages.hpp"
#include "widgets/values/boolValue.hpp"

using namespace editor;

PropsLayerPanel::PropsLayerPanel() {
	resourceInput = std::make_shared<ResourceInput>();
	resourceInput->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	layout->add(resourceInput);

	resourceInput->setType(RPGPP_RESOURCE_PROP);
	resourceInput->onPathChosen.connect([this](std::filesystem::path newPath) {
		setupState();
		onSubmit.invoke(bin);
	});

	onTouchContainer = std::make_shared<edui::Container>();
	onTouchContainer->render->border = 0;
	onTouchContainer->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	layout->add(onTouchContainer);

	onTouchValue = std::make_shared<BoolValue>();
	onTouchValue->setSize({1, 0}, {0, edui::EDUI_SECONDARY_HEIGHT});
	onTouchContainer->add(onTouchValue);

	onTouchValue->onValueChanged.connect([this](bool oldVal, bool newVal) {
		bin.onTouch = newVal;
		onSubmit.invoke(bin);
	});

	onTouchLabel = std::make_shared<edui::Label>();
	onTouchLabel->render->border = 0;
	onTouchLabel->setText("On Touch");
	onTouchLabel->translationId = "Room.Layer.OnTouch";
	onTouchLabel->layout = onTouchValue->layout;
	onTouchLabel->layout.width.scale = 0.5f;
	onTouchContainer->add(onTouchLabel);

	propsList = std::make_shared<PropertyList>();
	propsList->setSize({1, 0}, {1, -((edui::EDUI_SECONDARY_HEIGHT + INTERFACE_SPACING) * 2)});
	layout->add(propsList);

	propsList->onPropChange.connect([this](std::string title, ElementProperty var) {
		bin.props[title] = var;
		onSubmit.invoke(bin);
	});

	setupState();
}

RoomLayerObjVariant PropsLayerPanel::getVariant() { return bin; }

void PropsLayerPanel::setVariant(const RoomLayerObjVariant &var, bool filled) {
	if (!filled) return;

	PropInRoomBin bin = std::get<PropInRoomBin>(var);
	this->bin = bin;

	resourceInput->setPath(bin.source);
	onTouchValue->setValue(bin.onTouch);

	propsList->clearProps();
	for (auto &entry : bin.props) {
		propsList->addPropertyVar(entry.first, entry.second);
	}
}

void PropsLayerPanel::binToProp() {
	for (auto &binProp : bin.props) {
		prop.getInteractable().setProp(binProp.first, binProp.second);
	}
}

void PropsLayerPanel::drawVar(IVector pos) {
	int atlasTileSize = room->getWorldTileSize() / RPGPP_DRAW_MULTIPLIER;
	prop.setAtlasRect({0, 0, static_cast<float>(atlasTileSize), static_cast<float>(atlasTileSize)});
	prop.setWorldTilePos(pos.toFloat(), room->getWorldTileSize());
	prop.draw();
}

void PropsLayerPanel::place() {
	resourceInput->visible = true;

	bin = PropInRoomBin{};
	bin.source = resourceInput->getPath().string();

	setVariant(bin, true);
}

void PropsLayerPanel::edit() {
	resourceInput->visible = true;
	onTouchContainer->setVisible(true);
	propsList->setVisible(true);
}

void PropsLayerPanel::setupState(bool toProp) {
	auto path = resourceInput->getPath();

	bin.source = path.string();
	bool valid = false;
	prop = deserializeResource<Prop>(resourceInput->getFullPath(), valid);
	prop.loadFile();
	prop.alpha = PAGE_PLACE_ALPHA;
	prop.fullFilePath = resourceInput->getFullPath();

	resourceInput->setPath(bin.source);
	onTouchValue->setValue(bin.onTouch);

	propsList->clearProps();
	if (prop.getHasInteractable()) {
		auto &inter = prop.getInteractable();

		setupInteractableProps(inter);
	}
}

void PropsLayerPanel::setupInteractableProps(Interactable &interactable) {
	/*
	if (FileExists(interactable.getScriptSourcePath().c_str())) {
		auto &env = interactable.getEnvironment();
		auto &scripts = Editor::getInstance().getScripts();
		env = sol::environment(scripts.getState(), sol::create, scripts.getState().globals());

		std::string luaCode = LoadFileText(interactable.getScriptSourcePath().c_str());
		sol::protected_function_result res = scripts.getState().do_string(luaCode, env);
		if (!res.valid()) {
			sol::error err = res;
			Editor::getInstance().getInterface().showErrorMessage(err.what());
		} else {
			sol::object tableObj = env["props"];
			if (tableObj.is<sol::table>()) {
				sol::table table = tableObj.as<sol::table>();
				refreshScriptProps(table);
			}
		}
	}
	*/
	auto propsMap = interactable.getProperties();
	refreshScriptProps(propsMap);
}

void PropsLayerPanel::refreshScriptProps(std::map<std::string, ElementProperty> &map) {
	bin.props = {};
	propsList->clearProps();

	for (auto &item : map) {
		std::string propTitle = item.first;
		auto propVal = item.second;

		propsList->addPropertyVar(propTitle, propVal);
		bin.props[propTitle] = propVal;
	}
}
