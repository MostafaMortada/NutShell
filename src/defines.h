/* defines.h */

#ifndef DEFINES_H
#define DEFINES_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx/gfx.h"
//#include "gfx/icons.h"
//#include "gfx/wallpapers.h"

#define U8(str) ((const uint8_t *)(str))

#define WINTITLE_HEIGHT 16
#define MAX_WINDOW_NUM 32
#define GLYPH_WIDTH 6

#define COL_TRANS 0
#define COL_BLACK 1
#define COL_WHITE 2
#define COL_GRAY 3
#define COL_WALL 10

struct context_t {
	int cursorx;
	int cursory;
	bool mousedown;
	bool prev_mousedown;
	bool prev_mousedown_slowtimer;
	float cursorvx;
	float cursorvy;
	int idwindow_selected;
	int cursoricon;
};

struct filename_t {
	char name[9];
	uint8_t type;
};

#endif
