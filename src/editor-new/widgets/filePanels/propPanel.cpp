#include "widgets/filePanels/propPanel.hpp"

#include <memory>

#include "basicTypes.hpp"
#include "editor.hpp"
#include "prop.hpp"
#include "raylib.h"
#include "widgets/propertyList.hpp"
#include "widgets/values/valuewidget.hpp"
#include "widgets/windows/atlasRectDialog.hpp"

using namespace editor;

PropPanel::PropPanel() {
	// Properties
	properties = std::make_shared<PropertyList>();
	properties->translationId = "Prop.Props";
	properties->setPosition({1, -PROPERTIES_WIDTH}, {0, 0});
	properties->setSize({0, PROPERTIES_WIDTH}, {1, 0});
	add(properties);

	bindProp<Prop, ImageRef>("Texture", PROP_IMAGE, &Prop::getTexturePath, &Prop::setTextureFromPath);
	bindProp<Prop, Rectangle>("AtlasRect", PROP_ATLASRECT, &Prop::getAtlasRect, &Prop::setAtlasRect);
	auto atlasButton = properties->addButton("EditAtlasRect");
	bindProp<Prop, Rectangle>("CollisionRect", PROP_COLLISIONRECT, &Prop::getCollisionRect, &Prop::setCollisionRect);
	bindProp<Prop, InteractableRef>("Interactable", PROP_INTERACTABLE, &Prop::getInteractableRef,
									&Prop::setInteractableRef);

	atlasButton->onClicked.connect([this] { showAtlasRectDialog(); });
}

void PropPanel::init() {
	Prop &prop = resource->as<Prop>();

	properties->getProperty(PROP_IMAGE)->setValue(prop.getTexturePath());
	properties->getProperty(PROP_ATLASRECT)->setValue(prop.getAtlasRect());
	properties->getProperty(PROP_COLLISIONRECT)->setValue(prop.getCollisionRect());
	properties->getProperty(PROP_INTERACTABLE)->setValue(prop.getInteractableRef());
}

void PropPanel::showAtlasRectDialog() {
	auto dialog = std::make_shared<AtlasRectDialog>();

	Prop &prop = resource->as<Prop>();
	dialog->init(prop.getTexture(), prop.getAtlasRect());

	Editor::getInstance().getInterface().showTopWindow(dialog);

	dialog->onConfirmed.connect([this](Rectangle newAtlasRect) {
		auto oldAtlasRect = resource->as<Prop>().getAtlasRect();

		properties->getProperty(PROP_ATLASRECT)
			->as<ValueWidgetT<Rectangle>>()
			.onValueChanged.invoke(oldAtlasRect, newAtlasRect);
	});
}
