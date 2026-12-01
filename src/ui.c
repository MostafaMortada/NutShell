/* ui.c */

#include "ui.h"
#include "defines.h"
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <keypadc.h>
#include <graphx.h>
#include <sys/timers.h>
#include "input.h"
//#include "baseconv.h"

#define ARROW_REPEATTIMER 6
#define EDIT_REPEATTIMER 16

bool point_in_rect(int px, int py, int rx, int ry, int width, int height) {
	return
		px >= rx &&
		px < rx + width &&
		py >= ry &&
		py < ry + height;
}

struct bounds_t limit_box(int x, int y, int width, int height) {
	int minx = x;
	minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
	int miny = y;
	miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
	int maxx = minx + width;
	maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
	int maxy = miny + height;
	maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
	return (struct bounds_t){minx, miny, maxx-minx, maxy-miny};
}

void ui_box(uint8_t color, int x, int y, int width, int height, bool inset) {
	gfx_SetColor(COL_BLACK);
	/*for (int c = x; c < x + width; c += 2) {
		gfx_SetPixel(c + 1, y + height);
		gfx_SetPixel(c + 2, y + height + 1);
		gfx_SetPixel(c + 3, y + height + 2);
	}
	for (int r = y; r < y + height; r += 2) {
		gfx_SetPixel(x + width, r + 1);
		gfx_SetPixel(x + width + 1, r + 2);
		gfx_SetPixel(x + width + 2, r + 3);
	}*/
	gfx_Rectangle(x, y, width, height);
	gfx_Rectangle(x+1, y+1, width-2, height-2);
	gfx_SetColor(color);
	gfx_FillRectangle(x+2, y+2, width-4, height-4);
	gfx_SetColor(COL_WHITE);
	gfx_Line(x+1 + (inset ? width - 3 : 0), y+1  + (inset ? height - 3 : 0), x+1, y+height-2);
	gfx_Line(x+1  + (inset ? width - 3 : 0), y+1 + (inset ? height - 3 : 0), x+width-2, y+1);
}

void ditherscreen(uint8_t color) {
	gfx_SetColor(color);
	for (int y = 0; y < 240; y+=2) {
		gfx_HorizLine(0, y, 320);
	}
	return;
}
