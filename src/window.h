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
#define bring_to_front_pid(windows, pid) bring_to_front(windows, get_winindex_by_pid(windows, pid))

#define WINDOW_TYPE_PISTA   1
#define WINDOW_TYPE_FILEMAN 2
#define WINDOW_TYPE_SYSMON  3

struct window_t {
	bool active;
	int pid; // A unique ID tied to a window
	int x;
	int y;
	int width;
	int height;
	bool bordered;
	bool fullscreen;
	bool minimized;
	bool resizable;
	int oldx;
	int oldy;
	int oldwidth;
	int oldheight;
	char title[WINDOW_TITLE_STR_SIZE];
	const gfx_sprite_t *icon;
	uint8_t type;
	const uint8_t *rodata;
	int rodataoffset;
	void *userdata;
};

int smallest_available_pid(struct window_t *windows);
int get_winindex_by_pid(struct window_t *windows, int pid);
int new_window(struct window_t *windows, const char *title, uint8_t type, int width, int height);
int new_ps_window(struct window_t *windows, struct context_t *shellcontext, const uint8_t *data);
void bring_to_front(struct window_t *windows, int index);
bool set_fullscreen_mode(struct window_t *window, bool fullscreen);
int draw_window_frame(struct window_t *window, bool selected, const gfx_sprite_t **border);
bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
int exec_fileman    (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
int exec_sysmon     (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);
int exec_vbscript   (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents); // Definition coming soon

#endif
