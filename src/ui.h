/* ui.h */

#ifndef UI_H
#define UI_H

#include <keypadc.h>
#include <stdint.h>
#include <stdbool.h>

struct bounds_t {
	int x;
	int y;
	int width;
	int height;
};

bool point_in_rect(int px, int py, int rx, int ry, int width, int height);

struct bounds_t limit_box(int x, int y, int width, int height);

void ui_box(uint8_t color, int x, int y, int width, int height, bool inset);

void ditherscreen(uint8_t color);

#endif
