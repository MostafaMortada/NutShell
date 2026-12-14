/* window.h */

#ifndef WINDOW_H
#define WINDOW_H

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>
#include <graphx.h>

#define PS_SETWINDOWDIM 1
#define PS_ICON 2
#define PS_TEXT 3
#define PS_BOLD 5
#define PS_ITAL 6
#define PS_ULINE 7
#define PS_BR 10
#define PS_CURSOR 11
#define PS_BOUNDBOX 12
#define PS_BUTTON 15
#define PS_ENDBUTTON 16
#define PS_DRAWBUTTON 17
#define PS_MAIN 18
#define PS_SETWINDOWTITLE 19
#define PS_CENTERWINDOW 20
#define PS_IF 21
#define PS_ENDIF 22
#define PS_GOSECTION 23
#define PS_SECTION 24
#define PS_SETWINDOWOPTION 25
#define PS_END 255
#define PS_BORDERED 0
#define PS_FULLSCREEN 1
#define PS_RESIZABLE 2
#define PS_ACTIVE 3
#define PS_FALSE 0
#define PS_TRUE 1
#define PS_NO 0
#define PS_YES 1

#define blank_window(windows) (new_window(windows, "Untitled", 0, 64, 64))
#define new_ps_window(windows, shellcont, thing) new_window(windows, "Untitled", 1, 64, 64); win0.data = thing; draw_window(&win0, shellcont, false, false);

struct window_t {
	bool active;
	int pid; // This is to signify creation order
	int x;
	int y;
	int width;
	int height;
	bool bordered;
	bool fullscreen;
	bool minimized;
	int oldx;
	int oldy;
	int oldwidth;
	int oldheight;
	bool resizable;
	const char *title;
	const gfx_sprite_t *icon;
	uint8_t type;
	const uint8_t *data;
	int dataoffset;
};

//int create_window_struct(char *title, int width, int height);
int smallest_available_pid(struct window_t *windows);
int get_winindex_by_pid(struct window_t *windows, int pid);
int new_window(struct window_t *windows, const char *title, uint8_t type, int width, int height);
void bring_to_front(struct window_t *windows, int index);
bool set_fullscreen_mode(struct window_t *window, bool fullscreen);
bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
int exec_fileman(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
// int exec_vbscript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

#endif
