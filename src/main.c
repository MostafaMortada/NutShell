/* main.c */

#include <graphx.h>
#include <fileioc.h>
#include <keypadc.h>
#include <stdbool.h>
#include <sys/lcd.h>
#include <ti/vars.h>
#include <string.h>
#include "defines.h"
#include "font.h"
#include "ui.h"
#include "window.h"
//#include "filesystem.h"

#define cursor_in_rect(x, y, w, h) (point_in_rect(shellcontext.cursorx, shellcontext.cursory, (x), (y), (w), (h)))

#define selwindow (windows[shellcontext.idwindow_selected])
#define win0 (windows[0])

int main(void) {
	//if (0 == NtShIcon_init()) return 1;
	//if (0 == NtShBgs1_init()) return 1;

	static struct filename_t namelist_prgm[256];
	uint8_t namelistsize_prgm = 0;

	{
		for (int i = 0; i < 256; i++) {
			//strcpy(namelist_prgm[i], "\0\0\0\0\0\0\0\0\0\0");
			//namelist_prgm[i] = struct filename_t { name = "\0\0\0\0\0\0\0\0\0", type = 0};
			strcpy(namelist_prgm[i].name, "\0\0\0\0\0\0\0\0\0");
			namelist_prgm[i].type = 0;
		}

		{
			void *search_pos = NULL;

			for (;;) {
				uint8_t type;
				//const char *name = ti_DetectAny(&search_pos, "", &type);
				const char *name = ti_DetectAny(&search_pos, "", &type);

				if (name == NULL) {break;}

				//if (type != OS_TYPE_PRGM && type != OS_TYPE_PROT_PRGM) {continue;}
				if (type != OS_TYPE_APPVAR) {continue;}
				//if (type != filetype) {continue;}

				if (name[0] < 'A') {continue;}

				strcpy(namelist_prgm[namelistsize_prgm].name, name);
				namelist_prgm[namelistsize_prgm].type = type;
				namelistsize_prgm++;
			}
		}

	}

	//fs_init();

	gfx_Begin();
	gfx_SetPalette(mainpal, sizeof_mainpal, 0);

	gfx_SetFontData(font_mstmono);
	gfx_SetMonospaceFont(GLYPH_WIDTH);

	gfx_SetTransparentColor(COL_TRANS);

	static struct context_t shellcontext;
	shellcontext.cursorx = GFX_LCD_WIDTH / 2;
	shellcontext.cursory = GFX_LCD_HEIGHT / 2;
	shellcontext.mousedown = false;
	shellcontext.prev_mousedown = false;
	shellcontext.idwindow_selected = 0;
	shellcontext.cursoricon = 0;

	static struct window_t windows[MAX_WINDOW_NUM];

	new_window(windows, "Welcome!", 180, 56);
	win0.data = U8("\1\1This is NutShell. It is glorious.");

	new_window(windows, "Various tests", 256, 150);
	win0.data = U8(
"This window is for a few tests of the markup language this window manager-ish thing uses.\n\
\6\2Font styling\7\
\6\3Images\7\
\6\1Nothing\7\n\
End of content\0\
Font styling:\n\
\2The quick brown fox jumped over the lazy dog.\n\
\3The quick brown fox jumped over the lazy dog.\n\
\2\4The quick brown fox jumped over the lazy dog.\n\
\3The quick brown fox jumped over the lazy dog.\n\
\2\5The quick brown fox jumped over the lazy dog.\2\n\
\6\1Go back\7\n\0\
Images:\n\
\1\1\1\2\1\3\1\4\1\5\1\6\1\7\1\x08\1\x09\n\n\
\6\1Go back\7\n\0");
	win0.x = 0;
	win0.y = 0;

	new_window(windows, "File Explorer", 256, 128);
	win0.data = U8(
		"\xB\1\1\xA\7\n\6\2Programs\7\n\6\3Appvars \7\0"
		"\xB\1\1\xA\7\n\6\2Programs\7\n\6\3Appvars \7\x81\0"
		"\xB\1\1\xA\7\n\6\2Programs\7\n\6\3Appvars \7\x81\0"
	);

	bool dragging_window = false;
	bool resizing_window = false;
	int cx_at_drago = 0; // cursor x at drag origin
	int cy_at_drago = 0; //   "    y     "     "

	bool full_redraw = true;
	int frame = 0;

	float cxp = shellcontext.cursorx;
	float cyp = shellcontext.cursory;

	//fs_printdbgtree();

	while (kb_AnyKey());
	for(;;) {
		kb_Scan();
		if (!dragging_window && !shellcontext.mousedown) {
			if (kb_IsDown(kb_KeyGraph)) break;
			if (kb_IsDown(kb_KeyClear)) {
				selwindow.active = false;
				full_redraw = true;
			}
		}

		int prevcuricon = shellcontext.cursoricon;

		int prevcx = shellcontext.cursorx;
		int prevcy = shellcontext.cursory;
		{
			if (!(kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight) || kb_IsDown(kb_KeyUp) || kb_IsDown(kb_KeyDown))) {
				shellcontext.cursorvx = 0;
				shellcontext.cursorvy = 0;
			}

			if (kb_IsDown(kb_KeyLeft ) && shellcontext.cursorvx > 0) shellcontext.cursorvx = 0;
			if (kb_IsDown(kb_KeyRight) && shellcontext.cursorvx < 0) shellcontext.cursorvx = 0;
			if (kb_IsDown(kb_KeyUp   ) && shellcontext.cursorvy > 0) shellcontext.cursorvy = 0;
			if (kb_IsDown(kb_KeyDown ) && shellcontext.cursorvy < 0) shellcontext.cursorvy = 0;

			shellcontext.cursorvx = shellcontext.cursorvx + .005 * (kb_IsDown(kb_KeyRight) ? 1 : kb_IsDown(kb_KeyLeft) ? -1 : 0);
			shellcontext.cursorvy = shellcontext.cursorvy + .005 * (kb_IsDown(kb_KeyDown) ? 1 : kb_IsDown(kb_KeyUp) ? -1 : 0);

			if (shellcontext.cursorvx > 1) shellcontext.cursorvx = 1;
			if (shellcontext.cursorvy > 1) shellcontext.cursorvy = 1;
			if (shellcontext.cursorvx < -1) shellcontext.cursorvx = -1;
			if (shellcontext.cursorvy < -1) shellcontext.cursorvy = -1;

			int minx = (selwindow.active && resizing_window) ? selwindow.x + 32 : 0;
			int miny = (selwindow.active && resizing_window) ? selwindow.y + 32 : 0;
			minx = minx < 0 ? 0 : minx;
			miny = miny < 0 ? 0 : miny;

			cxp = cxp + shellcontext.cursorvx;
			cyp = cyp + shellcontext.cursorvy;
			cxp = cxp < minx ? minx : cxp > 319 ? 319 : cxp;
			cyp = cyp < miny ? miny : cyp > 239 ? 239 : cyp;

			shellcontext.cursorx = (int)cxp;
			shellcontext.cursory = (int)cyp;

			/*
			shellcontext.cursorx = shellcontext.cursorx + (kb_IsDown(kb_KeyRight) ? 1 : kb_IsDown(kb_KeyLeft) ? -1 : 0);
			shellcontext.cursory = shellcontext.cursory + (kb_IsDown(kb_KeyDown) ? 1 : kb_IsDown(kb_KeyUp) ? -1 : 0);*/
			shellcontext.cursorx = shellcontext.cursorx < minx ? minx : shellcontext.cursorx > 319 ? 319 : shellcontext.cursorx;
			shellcontext.cursory = shellcontext.cursory < miny ? miny : shellcontext.cursory > 239 ? 239 : shellcontext.cursory;
		}
		if ((frame - 1) % 32 == 0) shellcontext.prev_mousedown_slowtimer = shellcontext.mousedown;
		shellcontext.prev_mousedown = shellcontext.mousedown;
		shellcontext.mousedown = kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter);
		bool click = shellcontext.mousedown && !shellcontext.prev_mousedown;

		// remember to add null check here

		//if (shellcontext.idwindow_selected == -1 || !selwindow.active)

		int winright = selwindow.x + selwindow.width;
		int winbottom = selwindow.y + selwindow.height + (selwindow.bordered ? WINTITLE_HEIGHT : 0);

		bool boundbox_start = cursor_in_rect(0, 240 - 28, 28, 28);
		bool boundbox_titlebar_min = cursor_in_rect(
			winright - spr_titlebar_right_width,
			selwindow.y + 3,
			11, 11);
		bool boundbox_titlebar_max = cursor_in_rect(
			winright - spr_titlebar_right_width + 12,
			selwindow.y + 3,
			11, 11);
		bool boundbox_titlebar_close = cursor_in_rect(
			winright - spr_titlebar_right_width + 24,
			selwindow.y + 3,
			11, 11);
		bool boundbox_titlebar_full = cursor_in_rect(selwindow.x, selwindow.y, selwindow.width - spr_titlebar_right_width, WINTITLE_HEIGHT);
		bool boundbox_resizecorner = cursor_in_rect(
			winright - spr_resizewindow_width,
			winbottom - spr_resizewindow_height,
			spr_resizewindow_width,
			spr_resizewindow_height);

//		if (shellcontext.mousedown && !shellcontext.prev_mousedown) {
		if (!resizing_window && !dragging_window && click) {
			{
				bool cursoronbg = true;
				for (int i = 0; i < MAX_WINDOW_NUM; i++) {
					if (windows[i].active && cursor_in_rect(windows[i].x, windows[i].y, windows[i].width, windows[i].height + (windows[i].bordered ? WINTITLE_HEIGHT : 0))) {
						cursoronbg = false;
						if (i == 0) {shellcontext.idwindow_selected = 0; break;}
						if (i == shellcontext.idwindow_selected) break;

						shellcontext.idwindow_selected = 0;
						bring_to_front(windows, i);

						full_redraw = true;
						break;
					}
				}
				if (cursoronbg) { // If no window under cursor, select the background
					shellcontext.idwindow_selected = -1;
					full_redraw = true;
				}
			}

			if (boundbox_start) {
				shellcontext.idwindow_selected = new_window(windows, "Start menu", 100, 150);
				selwindow.x = 0;
				selwindow.y = 240 - 150 - 28;
				selwindow.bordered = false;
				selwindow.resizable = false;
				selwindow.data = U8("Start menu\n\6\2\1\xA" "About\7\nText\0NutShell CE Beta\nBy StephenM\nPlease do not redistribute\n\6\1Go back\7\n");
				full_redraw = true;
			}

			if (selwindow.bordered) {
				if (boundbox_titlebar_min) {
					// nothing yet
				} else if (boundbox_titlebar_max) {
					set_fullscreen_mode(&selwindow, !selwindow.fullscreen);
					full_redraw = true;
				} else if (boundbox_titlebar_close) {
					selwindow.active = false;
					full_redraw = true;
				} else if (boundbox_titlebar_full && !selwindow.fullscreen) {
					dragging_window = true;
					cx_at_drago = shellcontext.cursorx;
					cy_at_drago = shellcontext.cursory;
				}
			}

			if (boundbox_resizecorner && selwindow.resizable && !selwindow.fullscreen) {
				resizing_window = true;
				cx_at_drago = shellcontext.cursorx;
				cy_at_drago = shellcontext.cursory;
			}

		}

		if (!shellcontext.mousedown) {
			if (dragging_window) {
				full_redraw = true;
				dragging_window = false;
				selwindow.x = selwindow.x + shellcontext.cursorx - cx_at_drago;
				selwindow.y = selwindow.y + shellcontext.cursory - cy_at_drago;
			} else if (resizing_window) {
				full_redraw = true;
				resizing_window = false;
				selwindow.width = selwindow.width + shellcontext.cursorx - cx_at_drago;
				selwindow.height = selwindow.height + shellcontext.cursory - cy_at_drago;
			}
		}

		if (boundbox_start || (selwindow.bordered && (boundbox_titlebar_min || boundbox_titlebar_max || boundbox_titlebar_close)) || (selwindow.resizable && boundbox_resizecorner && !selwindow.fullscreen)) {
			shellcontext.cursoricon = shellcontext.mousedown ? shellcontext.cursoricon : 1;
		}

		if (dragging_window || resizing_window) {
			shellcontext.cursoricon = 3;
		}


		if (frame % 32 == 0 && selwindow.active) {
			shellcontext.cursoricon = 0;
			bool temp = draw_window(&selwindow, &shellcontext, true, false, namelist_prgm, namelistsize_prgm);
			if (temp) full_redraw = true;
		}

		if (full_redraw) {
			full_redraw = false;

			gfx_SetDrawScreen();

			{
				struct bounds_t b = limit_box(shellcontext.cursorx - 1, shellcontext.cursory - 1, cur_busyarrow_width + 2, cur_busyarrow_height + 2);
				gfx_BlitRectangle(gfx_buffer, b.x, b.y, b.width, b.height);
				gfx_TransparentSprite(cur_busyarrow, shellcontext.cursorx, shellcontext.cursory);
			}

			gfx_SetDrawBuffer();

			gfx_FillScreen(COL_WALL);
			//gfx_ScaledSprite_NoClip(bg_nut, 0, 0, 2, 1);

			gfx_SetDrawBuffer();

/*			ui_box(COL_GRAY, 0, 214, 320, 26);
			ui_box(COL_GRAY, 3, 217, 20, 20);
			gfx_TransparentSprite(spr_hazelnut2, 5, 219);*/

			ui_box(COL_GRAY, 0, 240-28, 28, 28, false);
			ui_box(COL_GRAY, 28, 240-28, 320-28, 28, false);
			gfx_TransparentSprite(spr_hazelnut1, 2, 240-26);

			int redr = -1;
			for (int i = MAX_WINDOW_NUM - 1; i >= 0; i--) {
				if (windows[i].active) redr = draw_window(&windows[i], &shellcontext, i == shellcontext.idwindow_selected, true, namelist_prgm, namelistsize_prgm) ? i : redr;
			}
			if (redr != -1) {
				for (int i = redr; i >= 0; i--) {
				}
			}

			gfx_BlitBuffer();
		}
		/*if (frame % 32 == 0 && selwindow != NULL) {
			gfx_SetDrawBuffer();
			int minx = selwindow.x;
			minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
			int miny = selwindow.y;
			miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
			int maxx = selwindow.x + selwindow.width;
			maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
			int maxy = selwindow.y + selwindow.height + (selwindow.bordered ? WINTITLE_HEIGHT : 0);
			maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
			draw_window(selwindow, &shellcontext, true, true);
			gfx_BlitRectangle(gfx_buffer, minx, miny, maxx - minx, maxy - miny);
		}*/

		gfx_SetDrawScreen();


		//if (frame & 8 && selwindow != NULL) draw_window(selwindow, &shellcontext, true);

/*			if (frame % 32 == 0 && selwindow != NULL) {

				gfx_SetDrawBuffer();
				int minx = selwindow.x;
				minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
				int miny = selwindow.y;
				miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
				int maxx = selwindow.x + selwindow.width;
				maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
				int maxy = selwindow.y + selwindow.height + (selwindow.bordered ? WINTITLE_HEIGHT : 0);
				maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;

				gfx_SetClipRegion(minx, miny, maxx, maxy);
				for (int i = MAX_WINDOW_NUM - 1; i >= 0; i--) {
					if (windows[i] != NULL) draw_window(windows[i], &shellcontext, i == shellcontext.idwindow_selected, i == shellcontext.idwindow_selected);
				}
				gfx_SetClipRegion(0, 0, 320, 240);
				gfx_SetDrawScreen();

//				gfx_BlitRectangle(gfx_buffer, minx, miny, maxx - minx, maxy - miny);

			}*/

		if (dragging_window) {
		//	gfx_BlitBuffer();

			if (shellcontext.cursorx != prevcx || shellcontext.cursory != prevcy) {
				int minx = selwindow.x + shellcontext.cursorx - cx_at_drago - 1;
				minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
				int miny = selwindow.y + shellcontext.cursory - cy_at_drago - 1;
				miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
				int maxx = selwindow.x + shellcontext.cursorx - cx_at_drago + selwindow.width + 2;
				maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
				int maxy = selwindow.y + shellcontext.cursory - cy_at_drago + selwindow.height + 2 + WINTITLE_HEIGHT;
				maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
				gfx_BlitRectangle(gfx_buffer, minx, miny, maxx - minx, maxy - miny);
			}
			gfx_SetColor(COL_WHITE);
			gfx_Rectangle(
				selwindow.x + shellcontext.cursorx - cx_at_drago,
				selwindow.y + shellcontext.cursory - cy_at_drago,
				selwindow.width,
				selwindow.height + WINTITLE_HEIGHT
			);
		}
		if (resizing_window) {
		//	gfx_BlitBuffer();

			if (shellcontext.cursorx != prevcx || shellcontext.cursory != prevcy) {
				int minx = selwindow.x - 1;
				minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
				int miny = selwindow.y - 1;
				miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
				int maxx = selwindow.x + shellcontext.cursorx - cx_at_drago + selwindow.width + 2;
				maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
				int maxy = selwindow.y + shellcontext.cursory - cy_at_drago + selwindow.height + 2 + WINTITLE_HEIGHT;
				maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
				gfx_BlitRectangle(gfx_buffer, minx, miny, maxx - minx, maxy - miny);
			}
			gfx_SetColor(COL_WHITE);
			gfx_Rectangle(
				selwindow.x,
				selwindow.y,
				selwindow.width + shellcontext.cursorx - cx_at_drago,
				selwindow.height + shellcontext.cursory - cy_at_drago + (selwindow.bordered ? WINTITLE_HEIGHT : 0)
			);
		}

		bool blit_cursor = (shellcontext.cursorx != prevcx || shellcontext.cursory != prevcy || shellcontext.cursoricon != prevcuricon);

		if (blit_cursor) {
			struct bounds_t b = limit_box(shellcontext.cursorx - 10, shellcontext.cursory - 10, cur_finger_width + 20, cur_finger_height + 20);
			gfx_BlitRectangle(gfx_buffer, b.x, b.y, b.width, b.height);
		}

		switch (shellcontext.cursoricon) {
			case 1:
				gfx_TransparentSprite(cur_finger, shellcontext.cursorx - 5, shellcontext.cursory - 1);
				break;
			case 3:
				gfx_TransparentSprite(cur_alldir, shellcontext.cursorx - 9, shellcontext.cursory - 9);
				break;
			default:
				gfx_TransparentSprite(cur_arrow, shellcontext.cursorx, shellcontext.cursory);
				break;
		}
		frame++;
	}

	gfx_End();
	while (kb_AnyKey());
	return 0;
}
