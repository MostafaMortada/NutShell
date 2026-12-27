/* wallpaper.c */

#include "wallpaper.h"
#include "defines.h"
#include <compression.h>
#include <fileioc.h>
#include <sys/lcd.h>
#include <graphx.h>
#include <keypadc.h>
#include <string.h>

void fullscreenerr(char *message) {
	gfx_FillScreen(COL_BLACK);
	gfx_SetTextFGColor(COL_WHITE);
	gfx_SetTextBGColor(COL_BLACK);
	//gfx_PrintStringXY("SHELL ERROR", 2, 2);
	print_centered(message, GFX_LCD_HEIGHT/2 - 10);
	print_centered("Press any key to go back.", GFX_LCD_HEIGHT/2 + 2);
	gfx_SwapDraw();
	while (kb_AnyKey());
	while (!kb_AnyKey());
	while (kb_AnyKey());
	return;
}

int load_wallpaper(char *varname) {
	uint8_t var = ti_Open(varname, "r");
	if (var == 0) {
		fullscreenerr("Failed to open wallpaper appvar!");
		return 1;
	}
	ti_Seek(0, SEEK_SET, var);
	struct wallpapervar_t *wall = (struct wallpapervar_t *) ti_GetDataPtr(var);
	char supposed_header[] = "NUTSHELLWALL";
	if (memcmp(supposed_header, wall->header, 12) != 0) {
		fullscreenerr("Invalid wallpaper!");
		return 2;
	}
	for (int i = 0; i < wall->palette_size; i+=2) {
		lcd_Palette[i/2 + 128] = wall->data[i] + wall->data[i + 1] * 256;
	}
	ti_Close(var);
	return 0;
}

int draw_wallpaper(char *varname) {
	uint8_t var = ti_Open(varname, "r");
	if (var == 0) {
		fullscreenerr("Failed to open wallpaper appvar!");
		return 1;
	}
	struct wallpapervar_t *wall = (struct wallpapervar_t *) ti_GetDataPtr(var);
	char supposed_header[] = "NUTSHELLWALL";
	if (memcmp(supposed_header, wall->header, 12) != 0) {
		fullscreenerr("Invalid wallpaper!");
		return 2;
	}
	zx7_Decompress(gfx_vbuffer, wall->data + wall->palette_size);
	ti_Close(var);
	return 0;
}

bool select_wallpaper(struct context_t *shellcontext) {
	struct filename_t namelist_wall[24];
	uint8_t namelistsize_wall = 0;

	// Find all wallpaper appvars
	{
		void *search_pos = NULL;
		for (;;) {
			const char *name = ti_Detect(&search_pos, "NUTSHELLWALL");
			if (name == NULL) {break;}
			if (namelistsize_wall >= sizeof(namelist_wall)) break;
			if (name[0] < 'A') {continue;}
			strcpy(namelist_wall[namelistsize_wall].name, name);
			namelist_wall[namelistsize_wall].type = 0; // unused field, but best to set it because why not
			namelistsize_wall++;
		}
	}

	gfx_SetDrawBuffer();
	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_WHITE);

	if (namelistsize_wall == 0) {
		fullscreenerr("No wallpapers were found!");
		return true;
	}

	bool ex = true;

	int opt = -1;
	for (;;) {
		bool up = false;
		bool down = false;
		bool enter = false;
		bool exit = false;
		while (kb_AnyKey());
		do {
			kb_Scan();
			up = kb_IsDown(kb_KeyUp);
			down = kb_IsDown(kb_KeyDown);
			enter = kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter);
			exit = kb_IsDown(kb_KeyClear);
			if (opt == -1) {opt = 0; break;}
		} while (! (up || down || enter || exit));
		if (exit) break;
		if (enter) {
			ex = false;
			strcpy(shellcontext->config.wallpaper_appvar, namelist_wall[opt].name);
			break;
		}
		if (up) opt--;
		if (down) opt++;
		if (opt < 0) opt = namelistsize_wall - 1;
		if (opt >= namelistsize_wall) opt = 0;
		load_wallpaper(namelist_wall[opt].name);
		draw_wallpaper(namelist_wall[opt].name);
		gfx_SetColor(COL_WHITE);
		gfx_FillRectangle(5, 15, 74, 8 * namelistsize_wall + 10);
		gfx_SetColor(COL_GRAY);
		gfx_Rectangle(5, 15, 74, 8 * namelistsize_wall + 10);
		gfx_SetTextXY(10, opt * 8 + 20);
		gfx_PrintChar(GLYPH_ARROW_RIGHT);
		for (int i = 0; i < namelistsize_wall; i++) {
			gfx_SetTextXY(20, i * 8 + 20);
			gfx_PrintString(namelist_wall[i].name);
		}
		gfx_SwapDraw();
	}

	while (kb_AnyKey());
	load_wallpaper(shellcontext->config.wallpaper_appvar);
	return ex;
}
