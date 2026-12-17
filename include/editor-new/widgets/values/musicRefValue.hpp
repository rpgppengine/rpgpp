#ifndef _EDITOR_WIDGETS_VALUES_MUSICREFVALUE_H
#define _EDITOR_WIDGETS_VALUES_MUSICREFVALUE_H

#include "basicTypes.hpp"
#include "edui/fileInput.hpp"
#include "widgets/values/valuewidget.hpp"

namespace editor {
struct MusicRefValue : public ValueWidgetT<MusicRef> {
	MusicRefValue();

	void setValue(const MusicRef &val) override;
	MusicRef getValue() override;

private:
	std::shared_ptr<edui::FileInput> input;
};
}  // namespace editor

#endif
