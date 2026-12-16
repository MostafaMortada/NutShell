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
#include "desktop.h"
//#include "filesystem.h"

struct filename_t namelist_prgm[256];
uint8_t namelistsize_prgm = 0;
struct filename_t namelist_appvar[256];
uint8_t namelistsize_appvar = 0;

int main(void) {
	//if (0 == NtShIcon_init()) return 1;
	//if (0 == NtShBgs1_init()) return 1;

	//static struct filename_t namelist_prgm[256];
	//uint8_t namelistsize_prgm = 0;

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

				if (type != OS_TYPE_PRGM && type != OS_TYPE_PROT_PRGM) {continue;}
				//if (type != OS_TYPE_APPVAR) {continue;}
				//if (type != filetype) {continue;}

				if (name[0] < 'A') {continue;}

				strcpy(namelist_prgm[namelistsize_prgm].name, name);
				namelist_prgm[namelistsize_prgm].type = type;
				namelistsize_prgm++;
			}
		}
	}

	{
		for (int i = 0; i < 256; i++) {
			strcpy(namelist_appvar[i].name, "\0\0\0\0\0\0\0\0\0");
			namelist_appvar[i].type = 0;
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

				strcpy(namelist_appvar[namelistsize_appvar].name, name);
				namelist_appvar[namelistsize_appvar].type = type;
				namelistsize_appvar++;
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

	strcpy(shellcontext.config.wallpaper_appvar, "KURAP2KA");

	load_wallpaper(shellcontext.config.wallpaper_appvar);

	static struct window_t windows[MAX_WINDOW_NUM];

	new_ps_window(windows, &shellcontext, ps_script_welcome);
	new_ps_window(windows, &shellcontext, ps_script_welcome);
	new_window(windows, "File Manager", 2, 240, 100);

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

	while (kb_AnyKey());

	desktop(windows, &shellcontext);

	gfx_End();
	while (kb_AnyKey());

	//asm_hook_install_getCSC();

	return 0;
}
