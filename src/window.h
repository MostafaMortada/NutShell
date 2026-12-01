/* window.h */

#ifndef WINDOW_H
#define WINDOW_H

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>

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

#endif
