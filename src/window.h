/* window.h */

#ifndef WINDOW_H
#define WINDOW_H

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>
#include <graphx.h>
#include "pistadefines.h"

#define NUMOFVARS_PISTA 32

#define WINDOW_TITLE_STR_SIZE 32

#define blank_window(windows) (new_window(windows, "Untitled", 0, 64, 64))
#define bring_to_front_pid(windows, pid) bring_to_front(windows, get_winindex_by_pid(windows, pid))

// Values for the `type` field in window_t struct
#define WINDOW_TYPE_PISTA    1
#define WINDOW_TYPE_FILEMAN  2
#define WINDOW_TYPE_SYSMON   3
#define WINDOW_TYPE_VBSCRIPT 4
#define WINDOW_TYPE_ASM      5

// Bitmasks for return value of the exec_* functions.
#define EXEC_OUTFLAG_FULLREDRAW (1<<0) // If set, window has requested a full screen redraw.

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
	int oldx;        // -|
	int oldy;        //  |- x, y, width, and height are stored here when window is set to fullscreen mode, they are restored when exiting fullscreen mode.
	int oldwidth;    //  |
	int oldheight;   // -|
	char title[WINDOW_TITLE_STR_SIZE];
	const gfx_sprite_t *icon;
	uint8_t type; // See WINDOW_TYPE_* defines above.
	const uint8_t *rodata;
	int rodataoffset;
	void *userdata;
	int userdata_size;
	struct program_t *asm_program;
};

struct program_t { // For assembly programs and such
	void *allocation;
	void *entry;
	uint24_t prog_size;
};

int smallest_available_pid(struct window_t *windows);

int get_winindex_by_pid(struct window_t *windows, int pid);

// For the uint8_t type parameter, see the WINDOW_TYPE_* defines at the top of the file.
int new_window(struct window_t *windows, const char *title, uint8_t type, int width, int height);

// A convenient shorthand to create a new window that runs on PistaScript.
int new_ps_window(struct window_t *windows, struct context_t *shellcontext, const uint8_t *data);

// There is also the macro bring_to_front_pid(windows, pid); (see top of file)
void bring_to_front(struct window_t *windows, int index);

bool set_fullscreen_mode(struct window_t *window, bool fullscreen);

// Previously I was just doing window.active=false; but now there's some actual cleanup that needs to be done
void close_window(struct window_t *window);

// Returns the height of the titlebar.
int draw_window_frame(struct window_t *window, bool selected, const gfx_sprite_t **border);

/*
 * The name is a bit outdated. Call this function to process a window in general.
 * Boolean returned is whether the window requested a full screen redraw.
 */
bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

/* ================================ *
 *    SPECIFIC WINDOW PROCESSORS    *   (exec_* functions)
 * ================================ */
// I'd rather you not call these functions directly, as *technically* draw_window is a wrapper for these, but eh *shruggie*
// Do some bitmask stuff for their output. bitwise AND it with EXEC_OUTFLAG_FULLREDRAW to know if the window requested a full screen redraw, you know the drill
// Currently this bit is the only one that does anything but more can be added later, we have 24 bits to work with after all

// Executes a PistaScript script (a Pistachio). Tokenized code is pointed to by window->rodata.
int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

// File manager
int exec_fileman    (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

// System monitor
int exec_sysmon     (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

// Visual Basic Script interpreter entry point. This is gonna be written by Voblit.
// Source code is pointed to by window->rodata.
// Function has no definition *yet*, it is only declared.
int exec_vbscript   (struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents);

#endif
