#include "widgets/windows/atlasRectDialog.hpp"

#include <memory>

#include "utils/editorConsts.hpp"
#include "widgets/worldView/atlasRectDialogCanvas.hpp"

using namespace editor;

AtlasRectDialog::AtlasRectDialog() {
	setSize({0, EDITOR_CHILD_WINDOW_WIDTH * 2}, {0, EDITOR_CHILD_WINDOW_HEIGHT * 2});
	centerLayout();
	setText("");
	translationId = "Prop.Props.EditAtlasRect";

	canvas = std::make_shared<AtlasRectDialogCanvas>();
	canvas->setSize({1, 0}, {1, 0});
	add(canvas);

	getOkButton().onClicked.connect([this] { onConfirmed.invoke(canvas->getBoundingBox().getRectangle()); });
}

void AtlasRectDialog::init(Texture texture, Rectangle atlasRect) { canvas->init(texture, atlasRect); }
