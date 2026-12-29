/* utils.h */

#ifndef UTILS_H
#define UTILS_H

#include "defines.h"
#include "window.h"
#include <stdbool.h>

#define cursor_in_rect(x, y, w, h) (point_in_rect(shellcontext->cursorx, shellcontext->cursory, (x), (y), (w), (h)))

struct bounds_t {
	int x;
	int y;
	int width;
	int height;
};

struct program_t *load_asm_program(void *src);

void save_shell_data(struct context_t *shellcontext, struct window_t *windows);
void load_shell_data(struct context_t *shellcontext, struct window_t *windows);

// Checks whether a point is in a rectangle (very useful description)
bool point_in_rect(int px, int py, int rx, int ry, int width, int height);

// Clamp a rectangle to screen boundaries
struct bounds_t limit_box(int x, int y, int width, int height);

#endif
