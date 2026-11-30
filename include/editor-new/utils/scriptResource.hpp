#ifndef _EDITOR_UTILS_SCRIPTRESOURCE_H
#define _EDITOR_UTILS_SCRIPTRESOURCE_H

#include "resource.hpp"

namespace editor {
class ScriptResource : public Resource {
public:
	ScriptResource();

	template <class Archive>
	void serialize(Archive &a) {
		a(fullFilePath);
	}
};
}  // namespace editor

#endif
