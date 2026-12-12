#include "widgets/values/scriptRefValue.hpp"

#include "basicTypes.hpp"
#include "editor.hpp"
#include "icons.hpp"

using namespace editor;

ScriptRefValue::ScriptRefValue() {
	auto projectBase = Editor::getInstance().getResources().getProject().getBasePath();

	input = std::make_shared<edui::FileInput>();
	input->setSize({1, 0}, {1, 0});

	input->lockBasePath(projectBase);
	input->addCategory("Script", {".lua"}, ICON_FILETYPE_CODE_XML);

	input->onValueChanged.connect([this, projectBase](edui::FileOption a, edui::FileOption b) {
		std::filesystem::path oldPath = a.fullPath;
		std::filesystem::path newPath = b.fullPath;
		if (oldPath.is_absolute()) {
			oldPath = std::filesystem::relative(a.fullPath);
		}
		if (newPath.is_absolute()) {
			newPath = std::filesystem::relative(b.fullPath);
		}

		ScriptRef old = {oldPath};
		ScriptRef newval = {newPath};

		onValueChanged.invoke(old, newval);
	});

	add(input);
}

ScriptRef ScriptRefValue::getValue() { return input->getValue().fullPath; }

void ScriptRefValue::setValue(const ScriptRef &val) { input->setValue({val.path}); }
