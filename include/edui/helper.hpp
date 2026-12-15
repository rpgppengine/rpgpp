#ifndef _EDUI_HELPER_H
#define _EDUI_HELPER_H

#include <string>
#include <vector>

#include "drawHelper.hpp"
#include "raylib.h"

struct CharsBlock {
	int start;
	int end;
};

/* Load an UTF-8 Block. */
void loadCodepointsBlock(std::vector<int> &vec, CharsBlock block);

/* Load all needed UTF-8 blocks. */
std::vector<int> loadFontCodepoints();

/* Calculate a Rectangle with inner padding. */
Rectangle paddingRect(Rectangle &rect, float padding);

/* Draw the text. Draws only part of it and returns true on overflown, otherwise draws the whole text and returns false.
 */
bool drawOverflownText(Rectangle rect, Font *font, float fontSize, float spacing, const std::string &text,
					   std::string *shownText);

void rectCenter(Rectangle &a, Rectangle *b);

std::string getTranslation(const std::string &id, const std::string &def);

Color parseColorString(const std::string &str);

bool stringInArr(const std::string &str, const std::vector<std::string> &vec);

#endif
