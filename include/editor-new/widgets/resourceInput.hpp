#ifndef _EDITOR_WIDGETS_RESOURCEINPUT_H
#define _EDITOR_WIDGETS_RESOURCEINPUT_H

#include <filesystem>
#include <memory>

#include "edui/iconTextButton.hpp"
#include "resource.hpp"
#include "widgets/windows/resourceInputWindow.hpp"
namespace editor {
struct ResourceInput : public edui::IconTextButton {
	ResourceInput();

	void leftMouseClicked() override;
	void leftMouseReleased() override;

	void setType(RPGPP_RESOURCE resType);
	void setPath(const std::filesystem::path &path);
	std::filesystem::path getPath();

private:
	bool hasType = false;
	RPGPP_RESOURCE resourceType;
	std::filesystem::path chosenPath;

	std::weak_ptr<ResourceInputWindow> weakWindow;
};
}  // namespace editor

#endif
