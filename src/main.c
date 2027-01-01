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
#include "utils.h"
#include "window.h"
#include "wallpaper.h"
#include "pista/tokenized/scripts.h"
#include "asm/hooks.h"
#include "desktop.h"
//#include "filesystem.h"

struct filename_t namelist_prgm[256];
uint8_t namelistsize_prgm = 0;
struct filename_t namelist_appvar[256];
uint8_t namelistsize_appvar = 0;

int runshell(void *data, int retval) {
#if 0
	printf((char*)data);
	while (kb_AnyKey());
	while (!kb_AnyKey());
	while (kb_AnyKey());
#endif

	{
		void *search_pos = NULL;

		for (;;) {
			uint8_t type;
			const char *name = ti_DetectAny(&search_pos, "", &type);
			if (name == NULL) {break;}
			if (type != OS_TYPE_PRGM && type != OS_TYPE_PROT_PRGM) {continue;}
			if (name[0] < 'A') {continue;}
			strcpy(namelist_prgm[namelistsize_prgm].name, name);
			namelist_prgm[namelistsize_prgm].type = type;
			namelistsize_prgm++;
		}
	}

	{
		void *search_pos = NULL;

		for (;;) {
			uint8_t type;
			const char *name = ti_DetectAny(&search_pos, "", &type);
			if (name == NULL) {break;}
			if (type != OS_TYPE_APPVAR) {continue;}
			if (name[0] < 'A') {continue;}
			strcpy(namelist_appvar[namelistsize_appvar].name, name);
			namelist_appvar[namelistsize_appvar].type = type;
			namelistsize_appvar++;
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

	strcpy(shellcontext.config.wallpaper_appvar, "Default");

	static struct window_t windows[MAX_WINDOW_NUM];

	shellcontext.windows = windows;

	new_ps_window(&shellcontext, ps_script_welcome);
	new_ps_window(&shellcontext, ps_script_welcome);
	new_window(windows, "File Manager", WINDOW_TYPE_FILEMAN, 240, 100);
	new_window(windows, "System Monitor", WINDOW_TYPE_SYSMON, 200, 40);
	new_window(windows, "ASMTEST1", WINDOW_TYPE_ASM, 100, 30);

	load_shell_data(&shellcontext, windows);
//	while (kb_AnyKey());

	desktop(windows, &shellcontext);

	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		free(windows[i].userdata);
	}

	gfx_End();
	while (kb_AnyKey());

	asm_hooks_installGetCSCHook();

	return 0;
}

int main(void) {
	return runshell("Start", 0);
}
