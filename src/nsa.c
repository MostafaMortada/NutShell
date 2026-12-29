/* nsa.c */

#include "nsa.h"

void nsa_SetTextXY(struct window_t *window, int x, int y) {
	gfx_SetTextXY(window->x + x, window->y + (window->bordered ? WINTITLE_HEIGHT : 0) + y);
	return;
}

void nsa_PutS(struct window_t *window, char *str) {
	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_WHITE);
	int i = 0;
	int ix = gfx_GetTextX();
	int lb = window->y + (window->bordered ? WINTITLE_HEIGHT : 0) + window->height;
	do {
		if (gfx_GetTextX() + gfx_GetCharWidth(str[i]) + 4 > window->width + window->x || str[i] == '\n') {
			gfx_SetTextXY(ix, gfx_GetTextY() + 10);
		}
		if (gfx_GetTextY() + 10 > lb) break;
		gfx_PrintChar(str[i]);
		i++;
	} while (str[i] != 0);
	return;
}
