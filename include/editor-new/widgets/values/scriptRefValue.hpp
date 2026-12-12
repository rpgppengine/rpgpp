#ifndef _EDITOR_WIDGETS_VALUES_SCRIPTREFVALUE_H
#define _EDITOR_WIDGETS_VALUES_SCRIPTREFVALUE_H

#include <memory>

#include "basicTypes.hpp"
#include "edui/fileInput.hpp"
#include "widgets/values/valuewidget.hpp"
namespace editor {
struct ScriptRefValue : public ValueWidgetT<ScriptRef> {
	ScriptRefValue();
	ScriptRef getValue() override;
	void setValue(const ScriptRef &val) override;

private:
	std::shared_ptr<edui::FileInput> input;
};
}  // namespace editor

#endif
