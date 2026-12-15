#ifndef _RPGPP_DRAWHELPER_H
#define _RPGPP_DRAWHELPER_H

#include "raylib.h"

#define RPGPP_DRAW_MULTIPLIER (3)

/* Constrain a value between lower nad upper limit. */
template <class T>
const T &constrain(const T &x, const T &a, const T &b) {
	if (x < a) {
		return a;
	} else if (b < x) {
		return b;
	} else
		return x;
}

void DrawRectangleLinesPro(Rectangle rect, Color color);
bool RectangleEquals(const Rectangle &a, const Rectangle &b);
Rectangle ScaleRectangle(Rectangle rect, float scale);

#endif
