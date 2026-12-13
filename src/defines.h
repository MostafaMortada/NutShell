/* defines.h */

#ifndef DEFINES_H
#define DEFINES_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx/gfx.h"
//#include "gfx/icons.h"
//#include "gfx/wallpapers.h"

#define U8(str) ((const uint8_t *)(str))

#define cursor_in_rect(x, y, w, h) (point_in_rect(shellcontext->cursorx, shellcontext->cursory, (x), (y), (w), (h)))

#define selwindow (windows[shellcontext->idwindow_selected])
#define win0 (windows[0])
#define DESKTOP -1

//#define WINTITLE_HEIGHT 17
#define WINTITLE_HEIGHT spr_titlebar_middle_height
#define TASKBAR_HEIGHT 28
#define TASKBAR_MARGIN 6
#define MAX_WINDOW_NUM 32
#define GLYPH_WIDTH 6

#define COL_TRANS 0
#define COL_BLACK 1
#define COL_WHITE 2
#define COL_GRAY 3
#define COL_SELECT 4
#define COL_WALL 10

enum cursor_icon_t {
	CURSOR_ICON_ARROW = 0,
	CURSOR_ICON_FINGER,
	CURSOR_ICON_BUSYARROW,
	CURSOR_ICON_ALLDIR
};

enum taskbar_behavior_t {
	TASKBAR_BEHAVIOR_SHOW = 0, // Always show taskbar
	TASKBAR_BEHAVIOR_FLEE,     // Hide taskbar when window is near
	TASKBAR_BEHAVIOR_HIDDEN    // Hide taskbar unless cursor is near
};

struct config_t {
	int taskbar_height;
	int taskbar_margin;
	enum taskbar_behavior_t taskbar_behavior;
	char wallpaper_appvar[9];
};

struct context_t {
	int cursorx;
	int cursory;
	bool mousedown;
	bool prev_mousedown;
	bool prev_mousedown_slowtimer; // This exists because the selected window is only processed every set number of frames rather than every frame
	float cursorvx; // Velocity
	float cursorvy; // "
	int idwindow_selected; // index into window array (-1 if the desktop is selected)
	enum cursor_icon_t cursoricon;
	int taskbar_yoffset;
	struct config_t config;
};

struct filename_t {
	char name[9];
	uint8_t type;
};


extern struct filename_t namelist_prgm[256];
extern uint8_t namelistsize_prgm;
extern struct filename_t namelist_appvar[256];
extern uint8_t namelistsize_appvar;

#endif
