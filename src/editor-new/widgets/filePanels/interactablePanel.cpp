#include "widgets/filePanels/interactablePanel.hpp"

#include <memory>
#include <string>

#include "basicTypes.hpp"
#include "editor.hpp"
#include "edui/childWindow.hpp"
#include "edui/verticalContainer.hpp"
#include "interactable.hpp"
#include "raylib.h"
#include "services/interface.hpp"
#include "sol/environment.hpp"
#include "sol/error.hpp"
#include "sol/forward.hpp"
#include "sol/types.hpp"
#include "widgets/varValuesList.hpp"

using namespace editor;

InteractablePanel::InteractablePanel() {
	// Properties
	properties = std::make_shared<PropertyList>();
	properties->translationId = "Interactable.Props";
	properties->setPosition({1, -PROPERTIES_WIDTH}, {0, 0});
	properties->setSize({0, PROPERTIES_WIDTH}, {0.5, -(INTERFACE_SPACING / 2)});
	add(properties);

	bindProp<Interactable, std::string>("DisplayName", INTERACTABLE_DISPLAYNAME, &Interactable::getDisplayTitle,
										&Interactable::setDisplayTitle);
	bindProp<Interactable, bool>("OnTouch", INTERACTABLE_ONTOUCH, &Interactable::isOnTouch, &Interactable::setOnTouch);
	bindProp<Interactable, ScriptRef>("Script", INTERACTABLE_SCRIPT, &Interactable::getScriptRef,
									  &Interactable::setScriptRef);

	// Script props table
	auto propsListWindow = std::make_shared<edui::ChildWindow>();
	propsListWindow->translationId = "Interactable.ScriptProps";
	propsListWindow->hideCloseButton();
	propsListWindow->setPosition({1, -PROPERTIES_WIDTH}, {0.5, (INTERFACE_SPACING / 2)});
	propsListWindow->setSize({0, PROPERTIES_WIDTH}, {0.5, -(INTERFACE_SPACING / 2)});
	add(propsListWindow);

	propsList = std::make_shared<VarValuesList>();
	propsList->render->border = 0;
	propsList->render->as<edui::VerticalContainerRender>().space = INTERFACE_SPACING;
	propsList->setSize({1, 0}, {1, 0});
	propsListWindow->add(propsList);
}

void InteractablePanel::init() {
	Interactable &interactable = resource->as<Interactable>();

	properties->getProperty(INTERACTABLE_DISPLAYNAME)->setValue(interactable.getDisplayTitle());
	properties->getProperty(INTERACTABLE_ONTOUCH)->setValue(interactable.isOnTouch());
	properties->getProperty(INTERACTABLE_SCRIPT)->setValue(interactable.getScriptRef());

	refresh();
}

void InteractablePanel::refresh() {
	Interactable &interactable = resource->as<Interactable>();

	propsList->deleteChildren();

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
}

void InteractablePanel::refreshScriptProps(sol::table &table) {
	for (auto &item : table) {
		if (item.first.is<std::string>() && item.second.is<ElementProperty>()) {
			std::string propTitle = item.first.as<std::string>();
			auto propVal = item.second.as<ElementProperty>();
			propsList->addItem(propTitle, propVal);
		}
	}
}
