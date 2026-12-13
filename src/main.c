/* main.c */

#include <graphx.h>
#include <fileioc.h>
#include <keypadc.h>
#include <stdbool.h>
#include <sys/lcd.h>
#include <sys/rtc.h>
#include <ti/vars.h>
#include <string.h>
#include "defines.h"
#include "font.h"
#include "ui.h"
#include "window.h"
#include "wallpaper.h"
#include "pista/include/scripts.h"
#include "asm/hooks.h"
//#include "filesystem.h"

#define cursor_in_rect(x, y, w, h) (point_in_rect(shellcontext.cursorx, shellcontext.cursory, (x), (y), (w), (h)))

#define selwindow (windows[shellcontext.idwindow_selected])
#define win0 (windows[0])
#define DESKTOP -1

int main(void) {
	//if (0 == NtShIcon_init()) return 1;
	//if (0 == NtShBgs1_init()) return 1;

	static struct filename_t namelist_prgm[256];
	uint8_t namelistsize_prgm = 0;

	{
		for (int i = 0; i < 256; i++) {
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

	//gfx_SetFontData(font_mstmono);
	//gfx_SetMonospaceFont(GLYPH_WIDTH);

	gfx_SetFontData(font_MstSans_data);
	gfx_SetFontSpacing(font_MstSans_spacing);

	gfx_SetTransparentColor(COL_TRANS);

	static struct context_t shellcontext;
	shellcontext.cursorx = GFX_LCD_WIDTH / 2;
	shellcontext.cursory = GFX_LCD_HEIGHT / 2;
	shellcontext.mousedown = false;
	shellcontext.prev_mousedown = false;
	shellcontext.idwindow_selected = 0;
	shellcontext.cursoricon = 0;
	shellcontext.taskbar_yoffset = 0;

	strcpy(shellcontext.config.wallpaper_appvar, "KURAPIKA");

	load_wallpaper(shellcontext.config.wallpaper_appvar);

	static struct window_t windows[MAX_WINDOW_NUM];

	new_ps_window(windows, ps_script_welcome);
	new_ps_window(windows, ps_script_welcome);

	/*new_window(windows, "Various tests", 256, 150);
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
	);*/

	bool dragging_window = false;
	bool resizing_window = false;
	int cx_at_drago = 0; // cursor x at drag origin
	int cy_at_drago = 0; //   "    y     "     "

	bool full_redraw = true;
	int frame = 0;

	// high(er) precision cursor position for proper velocity calculations
	float cxp = shellcontext.cursorx;
	float cyp = shellcontext.cursory;

	//fs_printdbgtree();


	// A bunch of debug stuff

	gfx_SetDrawScreen();
	gfx_FillScreen(COL_WHITE);
	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_WHITE);
	gfx_PrintStringXY("lcd_Palette", 10, 10);
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 32; c++) {
			gfx_SetColor(r * 32 + c);
			gfx_FillRectangle(c * 10, r * 10 + 30, 10, 10);
		}
	}
	gfx_PrintStringXY("Wallpaper appvar name: ", 0, 120);
	gfx_PrintString(shellcontext.config.wallpaper_appvar);

	while (kb_AnyKey());
	while (!kb_AnyKey());






	while (kb_AnyKey());
	for(;;) {
		kb_Scan();
		if (!dragging_window && !shellcontext.mousedown) {
			if (kb_IsDown(kb_KeyGraph)) break;
			if (kb_IsDown(kb_KeyClear) && shellcontext.idwindow_selected != DESKTOP) {
				selwindow.active = false;
				full_redraw = true;
				shellcontext.idwindow_selected = DESKTOP;
			}
		}

		enum cursor_icon_t prevcuricon = shellcontext.cursoricon;

		int prevcx = shellcontext.cursorx;
		int prevcy = shellcontext.cursory;
		{ // Move cursor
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

		int tbar_y = 240 - TASKBAR_HEIGHT - TASKBAR_MARGIN + shellcontext.taskbar_yoffset;
		bool boundbox_start = cursor_in_rect((TASKBAR_HEIGHT - spr_startmenu_width) / 2 + TASKBAR_MARGIN, tbar_y + TASKBAR_HEIGHT/2 - spr_startmenu_height/2, spr_startmenu_width, spr_startmenu_height);

		bool boundbox_titlebar_min = false;
		bool boundbox_titlebar_max = false;
		bool boundbox_titlebar_close = false;
		bool boundbox_titlebar_full = false;
		bool boundbox_resizecorner = false;
		if (shellcontext.idwindow_selected != DESKTOP) {
			int winright = selwindow.x + selwindow.width;
			int winbottom = selwindow.y + selwindow.height + (selwindow.bordered ? WINTITLE_HEIGHT : 0);
			boundbox_titlebar_min = cursor_in_rect(
				winright - spr_titlebar_right_width + 1,
				selwindow.y + 1,
				15, 15);
			boundbox_titlebar_max = cursor_in_rect(
				winright - spr_titlebar_right_width + 18,
				selwindow.y + 1,
				15, 15);
			boundbox_titlebar_close = cursor_in_rect(
				winright - spr_titlebar_right_width + 37,
				selwindow.y + 1,
				15, 15);
			boundbox_titlebar_full = cursor_in_rect(selwindow.x, selwindow.y, selwindow.width - spr_titlebar_right_width, WINTITLE_HEIGHT);
			boundbox_resizecorner = cursor_in_rect(
				winright - spr_resizewindow_width,
				winbottom - spr_resizewindow_height,
				spr_resizewindow_width,
				spr_resizewindow_height);
		}

		if (!resizing_window && !dragging_window && click) {
			if (cursor_in_rect(TASKBAR_MARGIN, 240 - TASKBAR_HEIGHT - TASKBAR_MARGIN + shellcontext.taskbar_yoffset, 320 - TASKBAR_MARGIN * 2, TASKBAR_HEIGHT)) {

			if (boundbox_start) {
				shellcontext.idwindow_selected = new_ps_window(windows, ps_script_start);
				full_redraw = true;
			}

			int ic = 0;
			for (int i = 0; i < MAX_WINDOW_NUM; i++) {
				int o = get_winindex_by_pid(windows, i);
				if (o != -1 && windows[o].icon) {
					int x = 38 + TASKBAR_MARGIN + ic * 24;
					int y = tbar_y + TASKBAR_HEIGHT/2 - 8;
					if (shellcontext.mousedown && !shellcontext.prev_mousedown && cursor_in_rect(x - 4, tbar_y, 24, TASKBAR_HEIGHT)) {
						shellcontext.idwindow_selected = 0;
						windows[o].minimized = false;
						bring_to_front(windows, o);
						full_redraw = true;
						break;
					}
					ic++;
				}
			}

			} else {


			{
				bool cursoronbg = true;
				for (int i = 0; i < MAX_WINDOW_NUM; i++) {
					if (windows[i].active && !windows[i].minimized && cursor_in_rect(windows[i].x, windows[i].y, windows[i].width, windows[i].height + (windows[i].bordered ? WINTITLE_HEIGHT : 0))) {
						cursoronbg = false;
						//if (i == 0) {shellcontext.idwindow_selected = 0; break;}
						if (i == shellcontext.idwindow_selected) break;

						shellcontext.idwindow_selected = 0;
						bring_to_front(windows, i);

						full_redraw = true;
						break;
					}
				}
				if (cursoronbg && shellcontext.idwindow_selected != DESKTOP) { // If no window under cursor, select the background
					shellcontext.idwindow_selected = DESKTOP;
					full_redraw = true;
				}
			}

			if (selwindow.bordered) {
				if (boundbox_titlebar_min) {
					selwindow.minimized = true;
					shellcontext.idwindow_selected = DESKTOP;
					full_redraw = true;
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
			shellcontext.cursoricon = shellcontext.mousedown ? shellcontext.cursoricon : CURSOR_ICON_FINGER;
		}

		if (dragging_window || resizing_window) {
			shellcontext.cursoricon = CURSOR_ICON_ALLDIR;
		}

		if (frame % 32 == 0) {
			shellcontext.cursoricon = CURSOR_ICON_ARROW;
			if (shellcontext.idwindow_selected != DESKTOP && selwindow.active) {
				if (draw_window(&selwindow, &shellcontext, true, false)) full_redraw = true;
			}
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
			draw_wallpaper(shellcontext.config.wallpaper_appvar);

			gfx_SetDrawBuffer();

			int redr = -1; // i forgot why i made this variable
			for (int i = MAX_WINDOW_NUM - 1; i >= 0; i--) {
				if (windows[i].active && !windows[i].minimized) redr = draw_window(&windows[i], &shellcontext, i == shellcontext.idwindow_selected, true) ? i : redr;
			}

			int tbar_y = 240 - TASKBAR_HEIGHT - TASKBAR_MARGIN + shellcontext.taskbar_yoffset;

			gfx_SetColor(COL_WHITE);
			gfx_FillRectangle(TASKBAR_MARGIN, tbar_y, 320 - TASKBAR_MARGIN * 2, TASKBAR_HEIGHT);
			/*for (int r = tbar_y; r < tbar_y + TASKBAR_HEIGHT; r+=2) {
				for (int c = TASKBAR_MARGIN; c < 320 - TASKBAR_MARGIN; c+=2) {
					gfx_SetPixel(c, r);
					gfx_SetPixel(c+1, r+1);
				}
			}*/
			gfx_SetColor(COL_GRAY);
			gfx_VertLine(TASKBAR_HEIGHT + TASKBAR_MARGIN, tbar_y + 4, TASKBAR_HEIGHT - 8);
			//gfx_HorizLine(0, 239 - TASKBAR_HEIGHT, 320);
			gfx_TransparentSprite(spr_startmenu, (TASKBAR_HEIGHT - spr_startmenu_width) / 2 + TASKBAR_MARGIN, tbar_y + TASKBAR_HEIGHT/2 - spr_startmenu_height/2);

			gfx_SetTextFGColor(COL_BLACK);
			gfx_SetTextBGColor(COL_WHITE);
			gfx_SetTextXY(286 - TASKBAR_MARGIN, tbar_y + TASKBAR_HEIGHT/2 - 4);
			{
				uint8_t time[3];
				boot_GetTime(&time[0], &time[1], &time[2]);
				gfx_PrintUInt(time[2], 2);
				gfx_PrintChar(':');
				gfx_PrintUInt(time[1], 2);
			}

			int ic = 0;
			gfx_SetColor(COL_SELECT);
			for (int i = 0; i < MAX_WINDOW_NUM; i++) {
				int o = get_winindex_by_pid(windows, i);
				if (o != -1 && windows[o].icon) {
					int x = 38 + TASKBAR_MARGIN + ic * 24;
					int y = tbar_y + TASKBAR_HEIGHT/2 - 8;
					if (shellcontext.idwindow_selected == o) gfx_FillRectangle(x-4, tbar_y, 24, TASKBAR_HEIGHT);
					gfx_TransparentSprite(windows[o].icon, x, y);
					ic++;
				}
			}
			if (full_redraw) continue;

			gfx_BlitBuffer();
		}

		gfx_SetDrawScreen();

		if (dragging_window) {
			if (shellcontext.cursorx != prevcx || shellcontext.cursory != prevcy) {
				struct bounds_t b = limit_box(
					selwindow.x + shellcontext.cursorx - cx_at_drago - 1,
					selwindow.y + shellcontext.cursory - cy_at_drago - 1,
					selwindow.width + 2,
					selwindow.height + 2 + WINTITLE_HEIGHT);
				gfx_BlitRectangle(gfx_buffer, b.x, b.y, b.width, b.height);
			}
			gfx_SetColor(COL_WHITE);
			gfx_Rectangle(
				selwindow.x + shellcontext.cursorx - cx_at_drago,
				selwindow.y + shellcontext.cursory - cy_at_drago,
				selwindow.width,
				selwindow.height + WINTITLE_HEIGHT // No titlebar check because if you're dragging a window, there's definitely a titlebar
			);
		}
		if (resizing_window) {
			if (shellcontext.cursorx != prevcx || shellcontext.cursory != prevcy) {
				struct bounds_t b = limit_box(
					selwindow.x - 1,
					selwindow.y - 1,
					shellcontext.cursorx - cx_at_drago + selwindow.width + 2,
					shellcontext.cursory - cy_at_drago + selwindow.height + 2 + (selwindow.bordered ? WINTITLE_HEIGHT : 0));
				gfx_BlitRectangle(gfx_buffer, b.x, b.y, b.width, b.height);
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
			case CURSOR_ICON_FINGER:
				gfx_TransparentSprite(cur_finger, shellcontext.cursorx - 5, shellcontext.cursory - 1);
				break;
			case CURSOR_ICON_ALLDIR:
				gfx_TransparentSprite(cur_alldir, shellcontext.cursorx - 9, shellcontext.cursory - 9);
				break;
			case CURSOR_ICON_ARROW:
			default:
				gfx_TransparentSprite(cur_arrow, shellcontext.cursorx, shellcontext.cursory);
				break;
		}

		/*
		gfx_SetTextBGColor(COL_WHITE);
		gfx_SetTextFGColor(COL_BLACK);
		gfx_SetTextXY(0, 0);
		gfx_PrintInt(win0.x, 8); gfx_PrintString(", ");
		gfx_PrintInt(win0.y, 8);
		gfx_SetTextXY(0, 8);
		gfx_PrintInt(win0.width, 8); gfx_PrintString(", ");
		gfx_PrintInt(win0.height, 8);
		*/
		frame++;
	}

	gfx_End();
	while (kb_AnyKey());

	//asm_hook_install_getCSC();

	return 0;
}
