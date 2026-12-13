#ifndef _RPGPP_DRAWHELPER_H
#define _RPGPP_DRAWHELPER_H

#include "raylib.h"

#define RPGPP_DRAW_MULTIPLIER (3)

void DrawRectangleLinesPro(Rectangle rect, Color color);
bool RectangleEquals(const Rectangle &a, const Rectangle &b);
Rectangle ScaleRectangle(Rectangle rect, float scale);

#endif
