/* utils.h */

#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

#define cursor_in_rect(x, y, w, h) (point_in_rect(shellcontext->cursorx, shellcontext->cursory, (x), (y), (w), (h)))

struct bounds_t {
	int x;
	int y;
	int width;
	int height;
};

// Checks whether a point is in a rectangle (very useful description)
bool point_in_rect(int px, int py, int rx, int ry, int width, int height);

// Clamp a rectangle to screen boundaries
struct bounds_t limit_box(int x, int y, int width, int height);

#endif
