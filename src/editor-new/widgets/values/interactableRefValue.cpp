#include "widgets/values/interactableRefValue.hpp"

#include "basicTypes.hpp"
#include "editor.hpp"
#include "icons.hpp"

using namespace editor;

InteractableRefValue::InteractableRefValue() {
	auto projectBase = Editor::getInstance().getResources().getProject().getBasePath();

	input = std::make_shared<edui::FileInput>();
	input->setSize({1, 0}, {1, 0});

	input->lockBasePath(projectBase);
	input->addCategory("Interactables", {".rinter"}, ICON_HELP_BOX);

	input->onValueChanged.connect([this, projectBase](edui::FileOption a, edui::FileOption b) {
		std::filesystem::path oldPath = a.fullPath;
		std::filesystem::path newPath = b.fullPath;
		if (oldPath.is_absolute()) {
			oldPath = std::filesystem::relative(a.fullPath);
		}
		if (newPath.is_absolute()) {
			newPath = std::filesystem::relative(b.fullPath);
		}

		InteractableRef old = {oldPath};
		InteractableRef newval = {newPath};

		onValueChanged.invoke(old, newval);
	});

	add(input);
}

void InteractableRefValue::setValue(const InteractableRef &value) { input->setValue({value.path}); }

InteractableRef InteractableRefValue::getValue() { return {input->getValue().fullPath}; }
