#include "widgets/values/musicRefValue.hpp"

#include "basicTypes.hpp"
#include "editor.hpp"

using namespace editor;

MusicRefValue::MusicRefValue() {
	auto projectBase = Editor::getInstance().getResources().getProject().getBasePath();

	input = std::make_shared<edui::FileInput>();
	input->setSize({1, 0}, {1, 0});

	input->lockBasePath(projectBase);
	input->addAudioCategory();

	input->onValueChanged.connect([this, projectBase](edui::FileOption a, edui::FileOption b) {
		std::filesystem::path oldPath = a.fullPath;
		std::filesystem::path newPath = b.fullPath;
		if (oldPath.is_absolute()) {
			oldPath = std::filesystem::relative(a.fullPath);
		}
		if (newPath.is_absolute()) {
			newPath = std::filesystem::relative(b.fullPath);
		}

		MusicRef old = {oldPath};
		MusicRef newval = {newPath};

		onValueChanged.invoke(old, newval);
	});

	add(input);
}

void MusicRefValue::setValue(const MusicRef &val) { input->setValue({val.path}); }

MusicRef MusicRefValue::getValue() { return input->getValue().fullPath; }
