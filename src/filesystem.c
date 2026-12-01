/* filesystem.c */

#include "filesystem.h"
#include "defines.h"
#include <fileioc.h>
#include <keypadc.h>
#include <graphx.h>
#include <string.h>

#if 0
int fs_init() {
	uint8_t h = ti_Open(FS_APPVAR, "r");
	if (h == 0) {
		uint8_t h = ti_Open(FS_APPVAR, "w");
		ti_Write(U8("\1My TI\n\1Programs\n\3HEXES\n\2\1Desktop\n\2\2\xFF\0"), 36, 1, h);
		ti_Close(h);
		return 1;
	} else {
		ti_Close(h);
		return 0;
	}
}

void fs_printdbgtree() {
	uint8_t h = ti_Open(FS_APPVAR, "r");
	uint8_t c = 0;
	uint8_t pc = 0;
	gfx_SetDrawScreen();
	gfx_FillScreen(COL_WHITE);
	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_WHITE);
	gfx_SetTextTransparentColor(255);
	int depth = 0;
	int cy = 0;
	int type = 0;
	for (;;) {
		pc = c;
		c = ti_GetC(h);
		if (c == 0xFF) break;
		gfx_SetTextXY(depth * 16 /*- (pc == 1 ? 8 : 0)*/, cy);
		switch (c) {
			case '\n':
				cy += 8;
				break;
			case 1:
				break;
			case 3:
				break;
			case 4:
				break;
			/*case 1:
				gfx_PrintString("dir ");
				depth++;
				goto def;
				break;*/
			case 2:
				gfx_SetTextXY(gfx_GetTextX() - 16, gfx_GetTextY());
				gfx_PrintChar('}');
				depth--;
				cy += 8;
				break;
			/*case 3:
				gfx_PrintString("prgm");
				goto def;
				break;
			case 4:
				gfx_PrintString("appvar");
				goto def;
				break;*/
			default:
			def:

				do {
					gfx_PrintChar(c);
					c = ti_GetC(h);
				} while (c != '\n');
				switch (pc) {
					case 1:
						gfx_PrintString("/ {");
						depth++;
						break;
					case 3:
						gfx_PrintString(".8xp");
						break;
					case 4:
						gfx_PrintString(".8xv");
						break;
					default:
						gfx_PrintString(" (unknown extension)");
						break;
				}
				cy += 8;
				break;
		}
	}
	ti_Close(h);
	while (kb_AnyKey());
	while (!kb_AnyKey());
	while (kb_AnyKey());
}

int fs_getoffset(char *path) {
	uint8_t h = ti_Open(FS_APPVAR, "r");
	uint8_t c = 0;
	uint8_t pc = 0;
	int depth = 0;
	int cy = 0;
	int type = 0;
	for (;;) {
		pc = c;
		c = ti_GetC(h);
		if (c == 0xFF) break;
		switch (c) {
			case 0:
				cy += 8;
				break;
			case 1:
				break;
			case 3:
				break;
			case 4:
				break;
			case 2:
				gfx_SetTextXY(gfx_GetTextX() - 16, gfx_GetTextY());
				gfx_PrintChar('}');
				depth--;
				cy += 8;
				break;
			default:
				do {
					gfx_PrintChar(c);
					c = ti_GetC(h);
				} while (c != '\n');
				switch (pc) {
					case 1:
						gfx_PrintString("/ {");
						depth++;
						break;
					case 3:
						gfx_PrintString(".8xp");
						break;
					case 4:
						gfx_PrintString(".8xv");
						break;
					default:
						gfx_PrintString(" (unknown extension)");
						break;
				}
				cy += 8;
				break;
		}
	}
	ti_Close(h);
	return 0;
}
#endif
