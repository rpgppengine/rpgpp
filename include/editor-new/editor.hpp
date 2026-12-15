#ifndef _EDITOR_EDITOR_H
#define _EDITOR_EDITOR_H
#include <filesystem>

#include "scriptService.hpp"
#define RAYGUI_CUSTOM_ICONS
#include <memory>

#include "icons.hpp"
#include "services/interface.hpp"
#include "services/resources.hpp"

namespace editor {
const int EDITOR_WINDOW_WIDTH = 800;
const int EDITOR_WINDOW_HEIGHT = 600;
const int EDITOR_FPS = 60;

class Editor {
public:
	Editor();
	~Editor();

	void run();

	void update();
	void draw();
	void unload();

	static Editor &getInstance();

	ScriptService &getScripts();
	Resources &getResources();
	Interface &getInterface();

	std::filesystem::path getResourcesPath();

private:
	static Editor *instance;

	std::unique_ptr<ScriptService> scripts = nullptr;
	std::unique_ptr<Resources> resources = nullptr;
	std::unique_ptr<Interface> interface = nullptr;
	void initWindow();
};
}  // namespace editor

#endif
