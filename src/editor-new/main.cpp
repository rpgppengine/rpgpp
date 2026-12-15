#include "raylib.h"
#include "tinyfiledialogs.h"
#define STR_IMPLEMENTATION
#include "editor.hpp"

int main() {
	editor::Editor editor;
	editor.run();

	return 0;
}
