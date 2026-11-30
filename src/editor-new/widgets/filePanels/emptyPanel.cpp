#include "widgets/filePanels/emptyPanel.hpp"

#include <memory>

#include "basicTypes.hpp"
#include "editor.hpp"
#include "edui/fileInput.hpp"
#include "edui/gui.hpp"
#include "edui/label.hpp"
#include "edui/textEdit.hpp"
#include "raylib.h"
#include "widgets/filePanels/filePanel.hpp"
#include "widgets/propertyList.hpp"

using namespace editor;

EmptyPanel::EmptyPanel() : FilePanel() {
	label = std::make_shared<edui::Label>();
	label->setText("EmptyPanel");
	label->setSize({1, 0}, {1, 0});
	label->render->as<edui::LabelRender>().horiAlign = edui::HorizontalAlignment::TEXT_MIDDLE;
	label->render->as<edui::LabelRender>().vertAlign = edui::VerticalAlignment::TEXT_CENTER;
	add(label);
}

void EmptyPanel::init() { label->setText(sourcePath); }
