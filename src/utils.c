/* utils.c */

#include "utils.h"
#include "window.h"
#include "asm/asm_utils.h"
#include <fileioc.h>
#include <string.h>

struct program_t *load_asm_program(void *src) {
	if (memcmp((uint8_t*)src, U8("NSP\1\0"), 5)) return NULL;
	uint48_t v = asm_return_jumptable_address();
	void *jt = (void*)(v & 0xFFFFFF);
	uint24_t jt_size = (uint24_t)((v >> 24) & 0xFFFFFF);

	uint24_t prog_index = ((uint24_t*)(src+5))[0];
	uint24_t prog_size = ((uint24_t*)(src+8))[0];
	uint24_t bss_size = ((uint24_t*)(src+11))[0];
	uint24_t file_size = prog_index + prog_size + bss_size;

	void *out = malloc(jt_size + prog_size + bss_size);
	if (!out) return NULL;
	memcpy(out, jt, jt_size);
	memcpy(out + jt_size, src + prog_index, prog_size);
	memset(out + jt_size + prog_size, 0, bss_size); // Initialize bss. So, no need for the userdata pointer in the window struct.
	asm_relocate_program(src + 14, out + jt_size);

	struct program_t *prgm = malloc(sizeof(struct program_t));
	prgm->allocation = out;
	prgm->entry = out + jt_size;
	prgm->prog_size = prog_size;
	return prgm;
}

// Okay these two functions are a lot more stable now

void save_shell_data(struct context_t *shellcontext, struct window_t *windows) {
	uint8_t handle = ti_Open(SAVEDATA_FILENAME, "w");
	if (handle == 0) return;
	ti_Write(shellcontext, sizeof(struct context_t), 1, handle);
	ti_Write(windows, sizeof(struct window_t), MAX_WINDOW_NUM, handle);
	uint24_t offset = 0;
	for (int i = 0; i < MAX_WINDOW_NUM; i++) { // The loop is to make sure each window's allocated data is stored in the appvar
		if (!windows[i].active) continue;
		if (!windows[i].userdata) continue;
		if (!windows[i].userdata_size) continue;
		ti_Write(windows[i].userdata, 1, windows[i].userdata_size, handle);
		free(windows[i].userdata);
		// Do not set windows[i] to NULL, since it's used as a check in load_shell_data as to whether a window *had* allocated data in the first place so that it can be reallocated
	}
	ti_Seek(sizeof(struct context_t), SEEK_SET, handle);
	ti_Write(windows, sizeof(struct window_t), MAX_WINDOW_NUM, handle); // I am writing windows twice because of the changes made to the array in the above loop
	ti_SetArchiveStatus(true, handle);
	ti_Close(handle);
}

void load_shell_data(struct context_t *shellcontext, struct window_t *windows) {
	uint8_t handle = ti_Open(SAVEDATA_FILENAME, "r");
	if (handle == 0) return;
	ti_Read(shellcontext, sizeof(struct context_t), 1, handle);
	ti_Read(windows, sizeof(struct window_t), MAX_WINDOW_NUM, handle);
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) continue;
		if (!windows[i].userdata) continue;
		if (!windows[i].userdata_size) continue;
		windows[i].userdata = malloc(windows[i].userdata_size);
		if (!windows[i].userdata_size) {windows[i].userdata_size = 0; continue;}
		ti_Read(windows[i].userdata, 1, windows[i].userdata_size, handle);
	}
	ti_Close(handle);
	ti_Delete(SAVEDATA_FILENAME);
}

bool point_in_rect(int px, int py, int rx, int ry, int width, int height) {
	return
		px >= rx &&
		px < rx + width &&
		py >= ry &&
		py < ry + height;
}

struct bounds_t limit_box(int x, int y, int width, int height) {
	int minx = x;
	minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
	int miny = y;
	miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
	int maxx = x + width;
	maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
	int maxy = y + height;
	maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
	return (struct bounds_t){minx, miny, maxx-minx, maxy-miny};
}
