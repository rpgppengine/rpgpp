#ifndef _EDITOR_WIDGETS_VALUES_VALUEWIDGET_H
#define _EDITOR_WIDGETS_VALUES_VALUEWIDGET_H

#include <variant>

#include "basicTypes.hpp"
#include "edui/container.hpp"
#include "edui/signal.hpp"

namespace editor {
struct ValueWidget : public edui::Container {
	edui::SignalT<ElementProperty> onVarChange;

	int preferredSize = 1;

	ValueWidget() { this->render->border = 0; }

	virtual void setValue(const ElementProperty &val) = 0;
	virtual ElementProperty getValueV() = 0;
};

template <typename T>
struct ValueWidgetT : public ValueWidget {
	edui::SignalT2<T, T> onValueChanged;

	ValueWidgetT<T>() {
		onValueChanged.connect([this](T oldVal, T newVal) { onVarChange.invoke(newVal); });
	}

	virtual void setValue(const T &val) = 0;
	virtual T getValue() = 0;

	void setValue(const ElementProperty &val) override {
		if (std::holds_alternative<T>(val)) {
			setValue(std::get<T>(val));
		}
	}

	ElementProperty getValueV() override { return getValue(); }
};
}  // namespace editor

#endif
