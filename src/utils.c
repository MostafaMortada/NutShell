/* utils.c */

#include "utils.h"
#include <fileioc.h>
#include <string.h>

// WARNING: THE FOLLOWING TWO FUNCTIONS ARE PROBABLY VERY UNSTABLE

uint8_t buffer[0x1000];

void save_shell_data(struct context_t *shellcontext, struct window_t *windows) {
	//ti_Delete(SAVEDATA_FILENAME);
	uint8_t handle = ti_Open(SAVEDATA_FILENAME, "w");
	if (handle == 0) return;
	int offset = 0; // Not particularly worried about this overflowing buffer[]
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) continue;
		if (!windows[i].userdata_size) continue;
		memcpy(buffer + offset, windows[i].userdata, windows[i].userdata_size);
		offset += windows[i].userdata_size;
		free(windows[i].userdata);
		windows[i].userdata = (void*)(offset - windows[i].userdata_size);
	}
	ti_Write(shellcontext, sizeof(struct context_t), 1, handle);
	ti_Write(windows, sizeof(struct window_t), MAX_WINDOW_NUM, handle);
	ti_Write(buffer, 1, 0x1000, handle);
	ti_SetArchiveStatus(true, handle);
	ti_Close(handle);
}

void load_shell_data(struct context_t *shellcontext, struct window_t *windows) {
	uint8_t handle = ti_Open(SAVEDATA_FILENAME, "r");
	if (handle == 0) return;
	ti_Read(shellcontext, sizeof(struct context_t), 1, handle);
	ti_Read(windows, sizeof(struct window_t), MAX_WINDOW_NUM, handle);
	ti_Read(buffer, 1, 0x1000, handle);
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) continue;
		if (!windows[i].userdata_size) continue;
		void *ptr = malloc(windows[i].userdata_size);
		memcpy(ptr, buffer + (uint24_t)(windows[i].userdata), windows[i].userdata_size);
		windows[i].userdata = ptr;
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
