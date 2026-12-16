/* wallpaper.h */

#ifndef WALLPAPER_H
#define WALLPAPER_H

#include "stdint.h"
#include "defines.h"

struct wallpapervar_t {
	char header[12];
	uint16_t palette_size;
	uint8_t palette[256];
	uint8_t compressed_data[];
};

void load_wallpaper(char *varname);
void draw_wallpaper(char *varname);
void select_wallpaper(struct context_t *shellcontext);

#endif
