/* window.h */

#ifndef WINDOW_H
#define WINDOW_H

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>
#include <graphx.h>
#include "pistadefines.h"

#define WINDOW_TITLE_STR_SIZE 32

#define blank_window(windows) (new_window(windows, "Untitled", 0, 64, 64))
#define new_ps_window(windows, shellcont, thing) new_window(windows, "Untitled", 1, 64, 64); win0.data = thing; draw_window(&win0, shellcont, false, false);
#define bring_to_front_pid(windows, pid) bring_to_front(windows, get_winindex_by_pid(windows, pid))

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
	char title[WINDOW_TITLE_STR_SIZE];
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
int exec_fileman    (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
// int exec_vbscript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

#endif
