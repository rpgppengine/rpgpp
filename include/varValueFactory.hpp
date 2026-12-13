#ifndef _RPGPP_VARVALUEFACTORY_H
#define _RPGPP_VARVALUEFACTORY_H

#include <cstddef>
#include <functional>
#include <map>
#include <string>

#include "basicTypes.hpp"
struct VarValueFactoryEntry {
	size_t index = 0;
	std::function<ElementProperty()> instantiate;
};

class VarValueFactory {
public:
	VarValueFactory();
	std::string getTitle(ElementProperty &prop);

private:
	std::map<std::string, VarValueFactoryEntry> entries = {};
	size_t lastIndex = 0;

	template <typename T>
	void addT(std::string title) {
		VarValueFactoryEntry entry;
		entry.index = lastIndex;
		entry.instantiate = [] {
			T item;
			return item;
		};
		entries[title] = entry;
		lastIndex++;
	}
};

#endif
