#include "edui/gui.hpp"

#include <filesystem>
#include <memory>
#include <string_view>
#include <utility>

#include "edui/container.hpp"
#include "edui/helper.hpp"
#include "edui/raygui_subset.hpp"
#include "edui/widget.hpp"
#include "ini.h"
#include "raylib.h"
#include "raymath.h"

using namespace edui;

Gui *Gui::instance = nullptr;

void Gui::processWidget(std::shared_ptr<Widget> &widget) {
	if (widget == nullptr) return;

	if (widget->mouseIsInRect()) {
		if (!notified) {
			notified = true;
			if (!widget->isContainer) {
				notifyChild(&widget);
			} else {
				int codepoint = 0;
				// auto [key, mod] = prepareKeyEvent(&codepoint);

				/*
				if (key != KEY_NULL) {
					lastKey = key;
					widget->keyPressed(key, mod, false);
				}
				*/

				/*
				KeyModifier mod;
				mod.alt = IsKeyDown(KEY_LEFT_ALT);
				mod.ctrl = IsKeyDown(KEY_LEFT_CONTROL);
				mod.shift = IsKeyDown(KEY_LEFT_SHIFT);

				if (lastKey != KEY_NULL && IsKeyDown(lastKey)) {
					widget->keyPressed(lastKey, mod, true);
				}
				*/

				notifyChild(&widget);
				widget->as<Container>().notifyChildren(this);
			}
		}

	} else {
		if (widget->notifiedMouseEnter) {
			widget->notifiedMouseEnter = false;
			widget->mouseLeft();
		}

		if (widget->deleteOnOutsideClick) {
			bool mouseIsInException = CheckCollisionPointRec(GetMousePosition(), widget->outsideClickException);
			if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !mouseIsInException) {
				widget->markDelete();
			}
		}
	}

	if (deferFlag) return;

	if (widget->deleteFlag) return;

	widget->calcRect(screenRect);
	widget->update();

	if (auto leftPtr = leftClickedWidget.lock()) {
		if (leftPtr->deleteFlag) {
			leftClickedWidget.reset();
		}
	}
}

void Gui::processVector(std::vector<std::shared_ptr<Widget>> &vec) {
	for (auto it = vec.begin(); it != vec.end();) {
		if (deferFlag) return;

		auto &widget = *it;

		if (widget == nullptr || widget->deleteFlag) {
			deferFlag = true;
			widget->onDeleted.invoke();
			if (widget->isContainer) {
				widget->as<Container>().deleteChildren();
			}
			it = vec.erase(it);
		} else {
			if (widget->deferFlag) {
				widget->deferFlag = false;
				it++;
				continue;
			}

			if (!widget->deleteFlag && !deferFlag && widget->visible) {
				processWidget(widget);
			}

			if (deferFlag) {
				return;
			}

			it++;
		}
	}
}

void Gui::update() {
	screenRect = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
	if (hasMenuBar && menuBar != nullptr) {
		if (menuBar->deferFlag) {
			menuBar->deferFlag = false;
			return;
		}

		processWidget(menuBar);

		float menuBarHeight = menuBar->rect.height;
		screenRect.y += menuBarHeight;
		screenRect.height -= menuBarHeight;
	}

	notified = false;
	for (int i = (EDUI_MAX_LAYERS - 1); i >= 0; i--) {
		processVector(arr[i]);
	}
	if (deferFlag) {
		deferFlag = false;
	}

	// key event
	KeyboardKey key = static_cast<KeyboardKey>(GetKeyPressed());
	KeyModifier mod;
	mod.alt = IsKeyDown(KEY_LEFT_ALT);
	mod.ctrl = IsKeyDown(KEY_LEFT_CONTROL);
	mod.shift = IsKeyDown(KEY_LEFT_SHIFT);
	int codepoint = GetCharPressed();

	if (key == KEY_KP_7 && codepoint == 0) {
		mod.numlock = true;
	}
	if (key == KEY_KP_1 && codepoint == 0) {
		mod.numlock = true;
	}

	if (auto sharedCurrent = current.lock()) {
		if (key != KEY_NULL) {
			lastKey = key;
			sharedCurrent->keyPressed(key, mod, false);
		}

		if (lastKey != KEY_NULL && IsKeyDown(lastKey)) {
			sharedCurrent->keyPressed(lastKey, mod, true);
		}

		while (codepoint != 0) {
			int size = 0;
			auto codepointStrC = CodepointToUTF8(codepoint, &size);
			std::string_view view = codepointStrC;
			sharedCurrent->charEntered(codepoint, view);

			codepoint = GetCharPressed();
		}

		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && !sharedCurrent->mouseIsInRect()) {
			sharedCurrent->unfocused();
			current.reset();
		}

		if (IsKeyReleased(KEY_ENTER) && sharedCurrent->unfocusOnEnter) {
			sharedCurrent->unfocused();
			current.reset();
		}
	}

	// custom key events
	for (auto &func : keyEvents) {
		if (func) {
			func(key, mod);
		}
	}

	if (auto leftPtr = leftClickedWidget.lock()) {
		if (!leftPtr->deleteFlag) {
			if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
				leftPtr->leftMouseReleased();
			}
		}
	}

	if (auto middlePtr = middleClickedWidget.lock()) {
		if (!middlePtr->deleteFlag) {
			if (IsMouseButtonReleased(MOUSE_MIDDLE_BUTTON)) {
				middlePtr->middleMouseReleased();
			}
		}
	}
}

void Gui::draw() {
	ClearBackground(background);

	if (hasMenuBar && menuBar != nullptr) {
		menuBar->draw();
	}

	for (int i = 0; i < EDUI_MAX_LAYERS; i++) {
		for (auto &widget : arr[i]) {
			if (widget->visible) {
				widget->draw();
			}
		}
	}
}

void Gui::add(std::shared_ptr<Widget> widget, int layerId) {
	if (layerId < 0 && layerId >= EDUI_MAX_LAYERS) return;

	if (widget->isContainer) {
		widget->as<Container>().gui = this;
		widget->as<Container>().setLayerId(layerId);
		for (auto &subwidget : widget->as<Container>().widgets) {
			subwidget->render->font = &this->font;
			subwidget->layerId = layerId;
		}
	}
	widget->render->font = &this->font;
	widget->layerId = layerId;
	arr[layerId].push_back(widget);
	widget->applyTheme(themeStruct);
	widget->calcRect(screenRect);
	widget->onAdded();
}

void Gui::addMenuBar(std::shared_ptr<Widget> widget) {
	if (widget->isContainer) {
		widget->as<Container>().gui = this;
		for (auto &subwidget : widget->as<Container>().widgets) {
			subwidget->render->font = &this->font;
		}
	}
	widget->render->font = &this->font;
	widget->applyTheme(themeStruct);
	widget->onAdded();

	menuBar = widget;
	menuBar->setSize({1, 0}, {0, 22});
	hasMenuBar = true;
}

size_t Gui::addKeyEvent(std::function<void(KeyboardKey, KeyModifier)> func) {
	keyEvents.push_back(func);
	return keyEvents.size() - 1;
}

void Gui::addKeyEvent(std::shared_ptr<Widget> container) {
	std::weak_ptr<Widget> weak = container;
	size_t id = addKeyEvent([this, weak](KeyboardKey key, KeyModifier mod) {
		if (auto sharedContainer = weak.lock()) {
			sharedContainer->keyPressed(key, mod, false);
		}
	});

	container->onDeleted.connect([this, id] { keyEvents.erase(keyEvents.begin() + id); });
}

void Gui::notifyChild(std::shared_ptr<Widget> *widget) {
	widget->get()->scrolled(GetMouseWheelMove());

	if (!widget->get()->notifiedMouseEnter) {
		widget->get()->mouseEntered();
		widget->get()->notifiedMouseEnter = true;
	}

	if (!FloatEquals(GetMouseDelta().x, 0.0f)) {
		auto mousePos = GetMousePosition();
		auto relative = mousePos;
		relative.x -= widget->get()->rect.x;
		relative.y -= widget->get()->rect.y;
		widget->get()->mouseMoved(GetMousePosition(), relative);
	}

	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		leftClickedWidget = *widget;
		widget->get()->leftMouseClicked();

		if (widget->get()->focusable) {
			if (!current.expired()) {
				current.lock()->unfocused();
			}
			current = *widget;
			current.lock()->focused();
		}
	}
	if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
		widget->get()->rightMouseClicked();
	}

	if (IsMouseButtonPressed(MOUSE_MIDDLE_BUTTON)) {
		middleClickedWidget = *widget;
		widget->get()->middleMouseClicked();
	}
}

void Gui::focusWidget(std::shared_ptr<Widget> widget) {
	if (widget->focusable) {
		// widget->leftMouseClicked();

		if (!current.expired()) {
			current.lock()->unfocused();
		}
		current = widget;
		current.lock()->focused();
	}
}

Rectangle Gui::getScreenRect() {
	Rectangle screenRect = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
	if (hasMenuBar && menuBar != nullptr) {
		float menuBarHeight = menuBar->rect.height;
		screenRect.y += menuBarHeight;
		screenRect.height -= menuBarHeight;
	}

	return screenRect;
}

void Gui::setFont(const char *fileName, int fontSize, int labelFontSize, int fontSpacing) {
	if (IsFontValid(font)) {
		UnloadFont(font);
	}

	this->labelFontSize = labelFontSize;
	this->fontSpacing = fontSpacing;

	auto codepoints = loadFontCodepoints();
	font = LoadFontEx(fileName, fontSize, codepoints.data(), codepoints.size());
}

void Gui::loadTranslation(const std::string &filePath) {
	mINI::INIFile file(filePath);
	file.read(translationStruct);

	for (auto &layer : arr) {
		for (auto &widget : layer) {
			widget->translate();
		}
	}
	if (hasMenuBar) {
		menuBar->translate();
	}
}

void Gui::loadTranslationNames(const std::string &filePath) {
	mINI::INIFile file(filePath);
	mINI::INIStructure struc;
	file.read(struc);

	languageNamesCount = 0;
	for (auto &pair : struc.get("Languages")) {
		languageNames[languageNamesCount] = {pair.first, pair.second};
		languageNamesCount++;
	}
}

void Gui::loadTheme(const std::string &name) {
	std::string key = name;
	for (int i = 0; i < themesCount; i++) {
		auto entry = themeEntries[i];
		if (entry.value.c_str() == name) {
			key = std::string(entry.key.c_str());
		}
	}
	std::filesystem::path fsPath = themesBaseDir;
	fsPath /= key;
	mINI::INIFile file(fsPath);
	file.read(themeStruct);

	background = parseColorString(themeStruct.get("Gui").get("Background"));
	for (auto &layer : arr) {
		for (auto &widget : layer) {
			widget->as<edui::Widget>().applyTheme(themeStruct);
			widget->unfocused();
		}
	}
	if (hasMenuBar) {
		menuBar->applyTheme(themeStruct);
		menuBar->unfocused();
	}
}

void Gui::loadThemesDir(const std::string &dirPath) {
	themesBaseDir = dirPath;
	themesCount = 0;
	if (DirectoryExists(dirPath.c_str())) {
		auto pathList = LoadDirectoryFilesEx(dirPath.c_str(), ".ini", false);
		for (int i = 0; i < pathList.count; i++) {
			std::string path = pathList.paths[i];
			std::string key = GetFileName(path.c_str());

			mINI::INIFile file(path);
			mINI::INIStructure struc;
			file.read(struc);

			std::string name = struc.get("Theme").get("Name");
			if (name.empty()) {
				name = key;
			}

			themeEntries[i] = {key, name};

			themesCount++;
		}
		UnloadDirectoryFiles(pathList);
	}
}

void Gui::loadIconsFile(const std::string &path) { GuiLoadIcons(path.c_str(), false); }

void Gui::unload() {
	if (IsFontValid(font)) {
		UnloadFont(font);
	}
}

void edui::processPseudoChild(Gui *gui, std::shared_ptr<edui::Widget> widget) {
	if (!widget->visible) return;

	if (widget->mouseIsInRect()) {
		gui->notifyChild(&widget);
		if (widget->isContainer) {
			widget->as<edui::Container>().notifyChildren(gui);
		}
	} else {
		if (widget->notifiedMouseEnter) {
			widget->notifiedMouseEnter = false;
			widget->mouseLeft();
		}
	}
}

std::pair<KeyboardKey, KeyModifier> Gui::prepareKeyEvent(int *codepoint) {
	KeyboardKey key = static_cast<KeyboardKey>(GetKeyPressed());
	KeyModifier mod;
	mod.alt = IsKeyDown(KEY_LEFT_ALT);
	mod.ctrl = IsKeyDown(KEY_LEFT_CONTROL);
	mod.shift = IsKeyDown(KEY_LEFT_SHIFT);
	*codepoint = GetCharPressed();

	if (key == KEY_KP_7 && *codepoint == 0) {
		mod.numlock = true;
	}
	if (key == KEY_KP_1 && *codepoint == 0) {
		mod.numlock = true;
	}

	return {key, mod};
}
