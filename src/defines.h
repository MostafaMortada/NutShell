/* defines.h */

#ifndef DEFINES_H
#define DEFINES_H

#include <stdbool.h>
#include <stdint.h>
#include "gfx/include/gfx.h" // Yes kinda shit move to include this in defines.h of all places but most files use *something* from this header and so it goes here :>

#define APPNAME ("NutShell")
#define VERSION ("UNNAMED BETA")

#define SAVEDATA_FILENAME ("NutShTmp")

#define U8(str) ((const uint8_t *)(str))

#define print_centered(message, y) gfx_PrintStringXY(message, (GFX_LCD_WIDTH - gfx_GetStringWidth(message)) / 2, (y))

#define gfx_SetTextX(x) gfx_SetTextXY((x), gfx_GetTextY())
#define gfx_SetTextY(y) gfx_SetTextXY(gfx_GetTextX(), (y))

// TODO: Replace all instances of selwindow with win0 because they are almost identical and it's redundant to have them both
#define selwindow (windows[shellcontext->idwindow_selected])
#define win0 (windows[0])
#define DESKTOP -1 // This is to be used by shellcontext->idwindow_selected, to signify whether the desktop is selected. may have to change that later.

#define WINTITLE_HEIGHT spr_titlebar_middle_height // Titlebar height
#define TASKBAR_HEIGHT 28 // TODO: Change this to shellcontext->config.taskbar_height
#define TASKBAR_MARGIN 0  // TODO: Change this to shellcontext->config.taskbar_margin
#define MAX_WINDOW_NUM 32
#define GLYPH_WIDTH 6 // Currently unused since the font is proportional

// Indices into the palette
#define COL_TRANS 0
#define COL_BLACK 1
#define COL_WHITE 2
#define COL_GRAY (spr_titlebar_left_gray->data[0])

#define COL_TI_BLUE     10
#define COL_TI_RED      11
#define COL_TI_BLACK    12
#define COL_TI_MAGENTA  13
#define COL_TI_GREEN    14
#define COL_TI_ORANGE   15
#define COL_TI_BROWN    16
#define COL_TI_NAVY     17
#define COL_TI_LTBLUE   18
#define COL_TI_YELLOW   19
#define COL_TI_WHITE    20
#define COL_TI_LTGRAY   21
#define COL_TI_MEDGRAY  22
#define COL_TI_GRAY     23
#define COL_TI_DARKGRAY 24

//#define COL_SELECT 4
//#define COL_WALL 10 // Background color (in case wallpaper wasn't able to be drawn)

#define GLYPH_ARROW_RIGHT 165 // ->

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
	enum taskbar_behavior_t taskbar_behavior; // TODO: make this actually do something
	char wallpaper_appvar[9]; // Appvar name
};

struct window_t; // Actual definition is in window.h

struct context_t {
	int cursorx;
	int cursory;
	bool mousedown;
	bool prev_mousedown;
	bool prev_mousedown_slowtimer; // This exists because the selected window is only processed every set number of frames rather than every frame
	bool mousedown2; // "Right"-click
	bool prev_mousedown2;
	bool prev_mousedown2_slowtimer;
	float cursorvx; // Velocity (~No shit~)
	float cursorvy; // ^
	int idwindow_selected; // index into window array (-1 if the desktop is selected) NOTE: see the defines above
	enum cursor_icon_t cursoricon;
	int taskbar_yoffset;
	struct config_t config;
	struct window_t *windows;
};

struct filename_t {
	char name[9];
	uint8_t type; // Standard TI-OS file type IDs from ti/vars.h
};

// Global filename arrays
// I should probably move these to filesystem.h or something
extern struct filename_t namelist_prgm[256];
extern uint8_t namelistsize_prgm;
extern struct filename_t namelist_appvar[256];
extern uint8_t namelistsize_appvar;

// This function is a replacement for `main`, to be callable from anywhere, `main` is basically a wrapper for this function
int runshell(void *data, int retval);

#endif
