/* wallpaper.c */

#include "wallpaper.h"
#include <compression.h>
#include <fileioc.h>
#include <sys/lcd.h>
#include <graphx.h>

void load_wallpaper(char *varname) {
	uint8_t var = ti_Open(varname, "r");
	if (var == 0) return;
	ti_Seek(0, SEEK_SET, var);
	struct wallpapervar_t *wall = (struct wallpapervar_t *) ti_GetDataPtr(var);
	for (int i = 0; i < 256; i+=2) {
		lcd_Palette[i/2 + 64] = wall->palette[i] + wall->palette[i + 1] * 256;
	}
	ti_Close(var);
	return;
}

void draw_wallpaper(char *varname) {
	uint8_t var = ti_Open(varname, "r");
	if (var == 0) return;
	ti_Seek(270, SEEK_SET, var);
	zx7_Decompress(gfx_vbuffer, ti_GetDataPtr(var));
	ti_Close(var);
	return;
}
