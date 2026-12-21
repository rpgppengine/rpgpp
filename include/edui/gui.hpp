#ifndef _EDUI_GUI_H
#define _EDUI_GUI_H

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "edui/widget.hpp"
#include "ini.h"
#include "raylib.h"

namespace edui {
const int EDUI_MAX_LAYERS = 10;
const int EDUI_DEFAULT_HEIGHT = 16;
const int EDUI_SECONDARY_HEIGHT = 26;

struct LanguageName {
	Str128 key;
	Str128 value;
};
const size_t EDUI_MAX_LANGUAGES = 128;

struct ThemeEntry {
	Str128 key;
	Str128 value;
};
const size_t EDUI_MAX_THEMES = 16;

struct Gui {
	static Gui *instance;

	/* The background color. */
	Color background = RAYWHITE;
	Font font;
	float labelFontSize = 16;
	float fontSpacing = 0;

	/* Whether the Gui has a menu bar at the top of the window. */
	bool hasMenuBar = false;
	std::shared_ptr<Widget> menuBar = nullptr;

	Vector2 lastMousePos;

	std::array<std::vector<std::shared_ptr<Widget>>, EDUI_MAX_LAYERS> arr = {};

	bool notified = false;

	/* Currently focused widget. */
	std::weak_ptr<Widget> current;
	std::weak_ptr<Widget> leftClickedWidget;
	std::weak_ptr<Widget> middleClickedWidget;

	Rectangle screenRect;

	/** Last KeyboardKey. */
	KeyboardKey lastKey = KEY_NULL;

	/* Custom key events */
	std::vector<std::function<void(KeyboardKey, KeyModifier)>> keyEvents;

	mINI::INIStructure translationStruct;
	std::array<LanguageName, EDUI_MAX_LANGUAGES> languageNames = {};
	size_t languageNamesCount = 0;

	std::string themesBaseDir = "";
	mINI::INIStructure themeStruct;
	std::array<ThemeEntry, EDUI_MAX_THEMES> themeEntries = {};
	size_t themesCount;

	/* Whether to skip a whole frame */
	bool deferFlag = false;

	Gui() {
		Gui::instance = this;
		font = GetFontDefault();
	}

	void update();
	void draw();

	void processVector(std::vector<std::shared_ptr<Widget>> &vec);
	void processWidget(std::shared_ptr<Widget> &widget);

	/* Add a widget to the Gui. */
	void add(std::shared_ptr<Widget> widget, int layerId = 0);

	void notifyChild(std::shared_ptr<Widget> *widget);

	void focusWidget(std::shared_ptr<Widget> widget);

	Rectangle getScreenRect();
	/* Set the font that will be used. */
	void setFont(const char *fileName, int fontSize, int labelFontSize, int fontSpacing);

	/* Add a MenuBar. */
	void addMenuBar(std::shared_ptr<Widget> widget);

	/* Add a custom key event */
	size_t addKeyEvent(std::function<void(KeyboardKey, KeyModifier)>);
	void addKeyEvent(std::shared_ptr<Widget> container);

	/* Load the names of the languages from an ini file. */
	void loadTranslationNames(const std::string &filePath);
	/* Load a translation from an ini file. */
	void loadTranslation(const std::string &filePath);

	/* Load a theme with the specified theme. */
	void loadTheme(const std::string &name);
	/* Load a directory with theme ini files. */
	void loadThemesDir(const std::string &dirPath);

	/* Load an .rgi file for icons. */
	void loadIconsFile(const std::string &path);

	std::pair<KeyboardKey, KeyModifier> prepareKeyEvent(int *codepoint);

	void unload();
};

void processPseudoChild(Gui *gui, std::shared_ptr<edui::Widget> widget);
}  // namespace edui

#endif
