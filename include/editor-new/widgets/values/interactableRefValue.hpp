#ifndef _EDITOR_WIDGETS_VALUES_INTERACTABLEREFVALUE_H
#define _EDITOR_WIDGETS_VALUES_INTERACTABLEREFVALUE_H

#include <memory>

#include "basicTypes.hpp"
#include "edui/fileInput.hpp"
#include "widgets/values/valuewidget.hpp"
namespace editor {
struct InteractableRefValue : public ValueWidgetT<InteractableRef> {
	InteractableRefValue();

	void setValue(const InteractableRef &value) override;
	InteractableRef getValue() override;

private:
	std::shared_ptr<edui::FileInput> input;
};
}  // namespace editor

#endif
