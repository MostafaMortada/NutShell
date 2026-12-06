/* window.h */

#ifndef WINDOW_H
#define WINDOW_H

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>

#define PS_SETWINDOWDIM 1
#define PS_ICON 2
#define PS_TEXT 3
#define PS_BOLD 5
#define PS_ITAL 6
#define PS_ULINE 7
#define PS_BR 10
#define PS_CURSOR 11
#define PS_BOUNDBOX 12
#define PS_MAIN 18
#define PS_SETWINDOWTITLE 19
#define PS_CENTERWINDOW 20
#define PS_IF 21
#define PS_ENDIF 22
#define PS_GOPAGE 23
#define PS_SECTION 24
#define PS_END 255

#define blank_window(windows) (new_window(windows, "Untitled", 64, 64))

struct window_t {
	bool active;
	int x;
	int y;
	int width;
	int height;
	bool bordered;
	bool fullscreen;
	int oldx;
	int oldy;
	int oldwidth;
	int oldheight;
	bool resizable;
	const char *title;
	uint8_t windowtype;
	const uint8_t *data;
	int dataoffset;
};

//int create_window_struct(char *title, int width, int height);
int new_window(struct window_t *windows, const char *title, int width, int height);
void bring_to_front(struct window_t *windows, int index);
bool set_fullscreen_mode(struct window_t *window, bool fullscreen);
bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents, struct filename_t *files, int file_count);
int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

#endif
