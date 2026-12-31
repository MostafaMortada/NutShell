/* window.c */

#include "window.h"
#include "defines.h"
#include "asm/asm_utils.h"
#include <string.h>
#include <graphx.h>
#include <keypadc.h>
#include <fileioc.h>
#include <ti/vars.h>
#include "ui.h" // Currently unused
#include "utils.h"

static const gfx_sprite_t * const icons[] = {
	NULL,
	ico_info,           // 1
	ico_warn,           // 2
	ico_folder,         // 3
	ico_file,           // 4
	ico_file_basic,     // 5
	ico_file_c,
	ico_file_bin,
	ico_file_icebin,    // 8
	ico_file_icesrc,
	ico_file_vbs,
	ico_file_py,        // 11
	ico_file_mid,
	ico_file_zip,
//	ico_14,
//	ico_15,
//	ico_16
};

int smallest_available_pid(struct window_t *windows) {
	int pid = 0;
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (windows[i].active && windows[i].pid == pid) {
			pid++;
			i = -1;
		}
	}
	return pid;
}

int get_winindex_by_pid(struct window_t *windows, int pid) {
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (windows[i].active && windows[i].pid == pid) {
			return i;
		}
	}
	return -1;
}

int new_window(struct window_t *windows, const char *title, uint8_t type, int width, int height) {
	int index = -1;
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) {
			struct window_t *window = &windows[i];
			window->active = true;
			window->pid = 0xFFFFFF;
			window->pid = smallest_available_pid(windows);
			strcpy(window->title, title);
			window->x = (GFX_LCD_WIDTH - width) / 2;
			window->y = (GFX_LCD_HEIGHT - TASKBAR_HEIGHT - TASKBAR_MARGIN - WINTITLE_HEIGHT - height) / 2;
			window->width = width;
			window->height = height;
			window->rodata = NULL;
			window->rodataoffset = 0;
			window->userdata = NULL;
			window->userdata_size = 0;
			window->asm_program = NULL;
			window->bordered = true;
			window->minimized = false;
			window->fullscreen = false;
			window->resizable = true;
			window->type = type;
			window->icon = NULL;
			window->ischild = false;
			switch (type) {
				case WINDOW_TYPE_PISTA:
					window->icon = ico_pistachio;
					window->userdata = calloc(NUMOFVARS_PISTA, 2);
					window->userdata_size = NUMOFVARS_PISTA * 2;
					break;
				case WINDOW_TYPE_FILEMAN:
					window->icon = ico_fileman;
					window->userdata = calloc(8, sizeof(uint24_t));
					((uint24_t*)window->userdata)[1] = (uint24_t)windows; // This literally only exists so that I can save window state to appvar before executing a program and I hate that I am doing this but I do NOT want to make windows[] a global because that will be more pain than it is worth
					window->userdata_size = 8 * sizeof(uint24_t);
					break;
				case WINDOW_TYPE_SYSMON:
					window->icon = ico_sysmon;
					break;
				case WINDOW_TYPE_VBSCRIPT:
					window->icon = ico_monokuma; // Voblit's pfp is Monokuma which is why this is here
					break;
				case WINDOW_TYPE_ASM: {
					window->icon = ico_file_bin;
					uint8_t handle = ti_Open(title, "r");
					if (handle == 0) break;
					window->asm_program = load_asm_program(ti_GetDataPtr(handle));
					ti_Close(handle);
					break;
				}
				default:
					break;
			}
			index = i;
			break;
		}
	}
	if (index == -1) return -1;
	bring_to_front(windows, index);
	return index;
}

int new_ps_window(struct context_t *shellcontext, const uint8_t *data) {
	int index = new_window(shellcontext->windows, "Pistachio", WINDOW_TYPE_PISTA, 64, 64);
	if (index == -1) return -1;
	shellcontext->windows[0].rodata = data;
	draw_window(&shellcontext->windows[0], shellcontext, true, false);
	return 0;
}

void bring_to_front(struct window_t *windows, int index) {
	if (windows[index].active) {
		for (int o = index; o > 0; o--) {
			struct window_t temp = windows[o];
			windows[o] = windows[o-1];
			windows[o-1] = temp;
		}
	}
	return;
}

bool set_fullscreen_mode(struct window_t *window, bool fullscreen) {
	if (window == NULL) return false;
	if (!window->active) return false;
	if (fullscreen) {
		if (window->fullscreen) return false;
		window->oldx      = window->x;
		window->oldy      = window->y;
		window->oldwidth  = window->width;
		window->oldheight = window->height;
		window->x         = 0;
		window->y         = 0;
		window->width     = GFX_LCD_WIDTH;
		window->height    = GFX_LCD_HEIGHT - TASKBAR_HEIGHT - TASKBAR_MARGIN - (window->bordered ? WINTITLE_HEIGHT : 0);
	} else {
		if (!window->fullscreen) return false;
		window->x      = window->oldx;
		window->y      = window->oldy;
		window->width  = window->oldwidth;
		window->height = window->oldheight;
	}
	window->fullscreen = fullscreen;
	return true;
}

void close_window(struct window_t *window) {
	if (!window->active) return;
	if (!window->ischild) {
		free(window->userdata);
		window->userdata = NULL;
		window->userdata_size = 0;
	}
	window->active = false;
	if (window->asm_program) {
		free(window->asm_program->allocation);
		free(window->asm_program);
		window->asm_program = NULL;
	}
	return;
}

int draw_window_frame(struct window_t *window, bool selected, const gfx_sprite_t **border) {
	gfx_SetClipRegion(0, 0, 320, 240);
	gfx_SetTextConfig(gfx_text_clip);
	int yoff = window->bordered ? border[1]->height : 0;
	int a = selected ? 0 : 3;
	int wx = window->x;
	int wy = window->y;
	int ww = window->width;
	int wh = window->height;

	gfx_SetTextFGColor(COL_WHITE);
	gfx_SetTextBGColor(COL_TRANS);
	gfx_SetTextTransparentColor(COL_TRANS);

	gfx_SetColor(COL_WHITE);
	gfx_FillRectangle(wx, wy + yoff, ww, wh);

	if (window->bordered) {
		gfx_SetColor(border[a+1]->data[0]);
		gfx_Rectangle(wx, wy + yoff - 1, ww, wh + 1);
		gfx_Rectangle(wx+1, wy + yoff - 1, ww - 2, wh);

		for (int o = 0; o < border[a+1]->height; o++) {
			gfx_SetColor(border[a+1]->data[o]);
			if (border[a+1]->data[o] != COL_TRANS) gfx_HorizLine(wx + border[a+0]->width, wy + o, ww - border[a+0]->width - border[a+2]->width + 1);
		}

		gfx_TransparentSprite(border[a+0], wx, wy);
		gfx_TransparentSprite(border[a+2], wx + ww - border[a+2]->width, wy);

		gfx_SetTextFGColor(selected ? COL_WHITE : border[a+0]->data[0]);
		gfx_PrintStringXY(window->title, wx + border[a+0]->width+21, wy + 5);
		gfx_SetTextFGColor(COL_WHITE);

		if (window->icon != NULL) {
			gfx_TransparentSprite(window->icon, wx + 1 + border[a+0]->width, wy + (WINTITLE_HEIGHT - window->icon->height)/2);
		}
	}

	if (window->resizable && !window->fullscreen) {
		gfx_TransparentSprite(spr_resizewindow, wx + ww - spr_resizewindow_width, wy + wh + yoff - spr_resizewindow_height);
	}

	return yoff;
}

bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
	if (!window) return false;
	if (!window->active) return false;
	gfx_SetClipRegion(0, 0, 320, 240);
	gfx_SetTextConfig(gfx_text_clip);

	const gfx_sprite_t *border[] = {
		spr_titlebar_left,
		spr_titlebar_middle,
		spr_titlebar_right,
		spr_titlebar_left_gray,
		spr_titlebar_middle_gray,
		spr_titlebar_right_gray,
	};
	//int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int yoff = window->bordered ? border[1]->height : 0;
	int wx = window->x;
	int wy = window->y;
	int ww = window->width;
	int wh = window->height;
	if (draw_contents) {
		yoff = draw_window_frame(window, selected, border);
	}
	gfx_SetTextFGColor(COL_BLACK);
	//if (!draw_contents && !selected) return false;

	//if (window->data == NULL) return false;

	int outflag = 0;
	switch (window->type) {
		case WINDOW_TYPE_PISTA:
			outflag = exec_pistascript(window, shellcontext, selected, draw_contents);
			break;
		case WINDOW_TYPE_FILEMAN:
			outflag = exec_fileman(window, shellcontext, selected, draw_contents);
			break;
		case WINDOW_TYPE_SYSMON:
			outflag = exec_sysmon(window, shellcontext, selected, draw_contents);
			break;
		case WINDOW_TYPE_VBSCRIPT:
			break;
		case WINDOW_TYPE_ASM:
			if (window->asm_program) {
				if (window->asm_program->allocation) {
					asm_enter_ns_asm_prgm(window->asm_program->entry, window, (selected?1<<0:0) | (draw_contents?1<<1:0));
#if 0
					if (draw_contents) {
						gfx_SetTextFGColor(COL_BLACK);
						gfx_SetTextBGColor(COL_WHITE);
						gfx_SetTextTransparentColor(COL_TRANS);
						gfx_SetTextXY(window->x, window->y - 10);
						gfx_PrintUInt((uint24_t)window->asm_program->entry, 8);
					}
#endif
				}
			}
		default:
			break;
	}
	if (outflag & EXEC_OUTFLAG_FULLREDRAW) return true;

	return false;
}

int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
	if (!window->rodata) return 0;

	int outflag = 0;

	int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int wx = window->x;
	int wy = window->y + yoff;
	int ww = window->width;
	int wh = window->height;

	// Bounding box
	int bbx = 2;
	int bby = 2;
	int bbw = ww - 4;
	int bbh = wh - 4;

	int cx = 0;
	int cy = 0;

	bool text_bold = false;
	bool text_ital = false; // TODO: Write a good italics character drawer for fucks sake
	bool text_uline = false;

	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_TRANS);
	gfx_SetTextTransparentColor(COL_TRANS);

	uint16_t *var = (uint16_t*)window->userdata;
	if (!var) close_window(window);

//	static uint24_t stack[32];
//	int sp = 0;
	int depth = 0;

	bool execute = true;
	int start_token = -1;
	int target_depth = -1;

	bool carry = false;

//	draw_contents = true;
	uint24_t i = window->rodataoffset;
	gfx_SetClipRegion(0, 0, 320, 240);
	for (;;) {
		if (window->rodata[i] == PS_END) {
			break;
		} else {
			if (execute) {
				gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
				gfx_SetClipRegion(wx + bbx, wy + bby, wx + bbx + bbw, wy + bby + bbh);
				gfx_SetTextFGColor(draw_contents ? COL_BLACK : COL_TRANS);
			}
			switch (window->rodata[i]) {
				case PS_SECTION:
					i++;
					break;
				case PS_CREATESUBWINDOW:
					if (execute) {
						//outflag |= EXEC_OUTFLAG_FULLREDRAW;
						uint8_t buf = gfx_GetDraw();
						gfx_SetDrawBuffer();
						shellcontext->idwindow_selected = new_window(shellcontext->windows, "Pistachio", WINDOW_TYPE_PISTA, 64, 64);
						window++;
						shellcontext->windows[0].rodata = window->rodata;
						shellcontext->windows[0].ischild = true;
						free(shellcontext->windows[0].userdata);
						shellcontext->windows[0].userdata = window->userdata;
						shellcontext->windows[0].userdata_size = window->userdata_size;
						struct bounds_t b = limit_box(shellcontext->windows[0].x, shellcontext->windows[0].y, shellcontext->windows[0].width, shellcontext->windows[0].height + (shellcontext->windows[0].bordered ? WINTITLE_HEIGHT : 0));
						gfx_BlitRectangle(gfx_buffer, b.x, b.y, b.width, b.height);
						gfx_SetDraw(buf);
					}
				case PS_GOSECTION:
					if (execute) {
						int j = 0;
						for (;;) {
							if (window->rodata[j] == PS_SECTION && window->rodata[j+1] == window->rodata[i+1]) {
								if (window->rodata[i] == PS_GOSECTION) {
									i = j - 2;
								} else {
									shellcontext->windows[0].rodataoffset = j;
									draw_window(&shellcontext->windows[0], shellcontext, true, false);
									selected = false;
								}
								depth = 0;
								start_token = -1;
								target_depth = -1;
								break;
							}
							if (
								window->rodata[j] == 0xFF &&
								window->rodata[j+1] == 0xFF &&
								window->rodata[j+2] == 0xFF &&
								window->rodata[j+3] == 0xFF
							) break; // Four END tokens in a row to signify EOF
							j++;
						}
					}
					i++;
					break;
				case PS_BOUNDBOX:
					if (execute) {
						bbx = var[PS_VAR_RX];
						bby = var[PS_VAR_RY];
						bbw = var[PS_VAR_RW];
						bbh = var[PS_VAR_RH];
					}
					break;
				case PS_SETEXECUTIONPOINT:
					if (execute) window->rodataoffset = i + 1;
					break;
				case PS_LOADNUM:
					if (execute) var[window->rodata[i+1]] = window->rodata[i+2] + (window->rodata[i+3]<<8);
					i += 3;
					break;
				case PS_COPY:
					if (execute) var[window->rodata[i+1]] = var[window->rodata[i+2]];
					i += 2;
					break;
				case PS_SETWINDOWDIM:
					if (execute) {
						window->width = window->rodata[i + 1] + window->rodata[i + 2] * 256;
						window->height = window->rodata[i + 3];
					}
					i += 3;
					break;
				case PS_SETWINDOWTITLE:
					if (execute) strcpy(window->title, (char*)(window->rodata + i + 1));
					i += strlen((char*)(window->rodata + i + 1)) + 1;
					break;
				case PS_SETWINDOWOPTION: {
					if (execute) {
					switch (window->rodata[i+1]) {
						case PS_BORDERED:
							window->bordered = window->rodata[i+2] != PS_FALSE;
							break;
						case PS_FULLSCREEN:
							set_fullscreen_mode(window, window->rodata[i+2] != PS_FALSE);
							break;
						case PS_RESIZABLE:
							window->resizable = window->rodata[i+2] != PS_FALSE;
							break;
						case PS_ACTIVE:
							if (window->rodata[i+2] == PS_FALSE) close_window(window);
							outflag |= EXEC_OUTFLAG_FULLREDRAW;
							break;
						default:
							break;
					}
					}
					i += 2;
					break;
				}
				case PS_CENTERWINDOW:
					if (execute) {
						window->x = (GFX_LCD_WIDTH - window->width) / 2;
						window->y = (GFX_LCD_HEIGHT - TASKBAR_HEIGHT - TASKBAR_MARGIN - WINTITLE_HEIGHT - window->height) / 2;
					}
					break;
				case PS_CLOSEIFUNFOCUSED:
					if (selected) break; // Only continues if window is not selected, and then the window is closed
				case PS_CLOSEWINDOW:
					if (execute) {
						close_window(window);
						outflag |= EXEC_OUTFLAG_FULLREDRAW;
					}
					break;
				case PS_REQUESTFULLREDRAW:
					if (execute) outflag |= EXEC_OUTFLAG_FULLREDRAW;
					break;
				case PS_WINDOWTOMOUSE:
					if (execute) {
						window->x = shellcontext->cursorx;
						window->y = shellcontext->cursory;
					}
					break;
				case PS_ICON:
					i++;
					if (execute) {
						int index = (int)(window->rodata[i]);
						if (index < 1 || index >= sizeof(icons)/sizeof(icons[0])) break;
						const gfx_sprite_t *icon = icons[index];
						if (!icon) break;
						if (draw_contents) gfx_TransparentSprite(icon, gfx_GetTextX(), gfx_GetTextY());
						cx += icon->width;
					}
					break;
				case PS_CURSOR:
					if (execute) {
						cx = var[PS_VAR_RX];
						cy = var[PS_VAR_RX];
					}
					//i += 2;
					break;
				//case PS_DRAWRECTANGLE:
				case PS_DRAWBUTTON:
					if (execute) {
						gfx_SetColor(COL_GRAY);
						if (draw_contents)
						gfx_Rectangle(wx + bbx + var[PS_VAR_RX], wy + bby + var[PS_VAR_RY], var[PS_VAR_RW], var[PS_VAR_RH]);
					}
					//i += 3;
					break;
				case PS_BUTTON: {
					if (execute) {
						int bx = wx + bbx + var[PS_VAR_RX];
						int by = wy + bby + var[PS_VAR_RY];
						int bw = var[PS_VAR_RW];
						int bh = var[PS_VAR_RH];
						if (selected && cursor_in_rect(bx, by, bw, bh)) {
							shellcontext->cursoricon = CURSOR_ICON_FINGER;
							if (shellcontext->mousedown && !shellcontext->prev_mousedown_slowtimer) {
								shellcontext->mousedown = false;
								break;
							}
						}
						execute = false;
						start_token = PS_BUTTON;
						target_depth = depth;
					}
					depth++;
					break;
				}
				case PS_ENDBUTTON:
					depth--;
					if (!execute && start_token == PS_BUTTON && depth == target_depth) execute = true;
					break;
				case PS_IF:
					if (execute) {
						uint16_t v1 = var[window->rodata[i+1]];
						uint16_t v2 = var[window->rodata[i+3]];
						uint8_t oper = window->rodata[i+2];
						if (
							(v1 == v2 && oper == PS_CMP_EQU    ) ||
							(v1 >  v2 && oper == PS_CMP_GR     ) ||
							(v1 >= v2 && oper == PS_CMP_GREQU  ) ||
							(v1 <  v2 && oper == PS_CMP_LESS   ) ||
							(v1 <= v2 && oper == PS_CMP_LESSEQU) ||
							(v1 != v2 && oper == PS_CMP_NEQU   )
						) {
							i += 3;
							depth++;
							break;
						}
						execute = false;
						start_token = PS_IF;
						target_depth = depth;
					}
					i += 3;
					depth++;
					break;
				case PS_ENDIF:
					depth--;
					if (!execute && start_token == PS_IF && depth == target_depth) execute = true;
					break;
				case PS_BR:
					if (!execute) break;
					cx = 0;
					cy += 10;
					break;
				case PS_TEXT:
					if (!execute) {
						i += strlen(window->rodata + i + 1) + 1;
						break;

					}
					i++;
					do {
						if (cx + gfx_GetCharWidth(window->rodata[i]) > bbw || window->rodata[i] == '\n') {
							cx = 0;
							cy += 10;
							gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
//							if (window->rodata[i] == '\n') i++;
						}
						if (cy + 10 > bbh) {
							do {
								i++;
							} while (window->rodata[i] != 0);
							break;
						}
						if (draw_contents) {
							if (text_uline) {
								gfx_SetColor(COL_BLACK);
								gfx_HorizLine(gfx_GetTextX(), gfx_GetTextY()+8, gfx_GetCharWidth(window->rodata[i]) + 1);
							};
							gfx_PrintChar(window->rodata[i]);
							if (text_bold) {
								gfx_SetTextXY(gfx_GetTextX() - gfx_GetCharWidth(window->rodata[i]) + 1, gfx_GetTextY());
								gfx_PrintChar(window->rodata[i]);
								cx++;
							}
						} else {
							if (text_bold) cx++;
						}
						cx += gfx_GetCharWidth(window->rodata[i]);
						i++;
					} while (window->rodata[i] != 0);
					text_bold = false;
					text_ital = false;
					text_uline = false;
					break;
				case PS_BOLD:
					if (execute) text_bold = !text_bold;
					break;
				case PS_ITAL:
					if (execute) text_ital = !text_ital;
					break;
				case PS_ULINE:
					if (execute) text_uline = !text_uline;
					break;
				case PS_ADD:
					if (execute) {
						uint24_t val = var[window->rodata[i+1]] + var[window->rodata[i+2]] + (carry && window->rodata[i+3] == PS_CARRY ? 1 : 0);
						carry = val > 0xFFFF;
						var[window->rodata[i+1]] = (uint16_t)val;
					}
					i += 3;
					break;
				case PS_SUB:
					if (execute) {
						uint24_t val = var[window->rodata[i+1]] - var[window->rodata[i+2]] - (carry && window->rodata[i+3] == PS_CARRY ? 1 : 0);
						carry = var[window->rodata[i+1]] < var[window->rodata[i+2]] + (carry && window->rodata[i+3] == PS_CARRY ? 1 : 0);
						var[window->rodata[i+1]] = (uint16_t)val;
					}
					i += 3;
					break;
				default:
					break;
			}
		}

		if (window->rodata[i] == PS_SETEXECUTIONPOINT) break;

		/*if (cx + gfx_GetCharWidth(window->rodata[i]) > bbw) {
			cx = 0;
			cy += 10;
			gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
		}*/
		i++;
	}

	gfx_SetClipRegion(0, 0, 320, 240);

	return outflag;
}

int exec_fileman(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
	int outflag = 0;
	// Use window->dataoffset to specify where in the window you are. Yeah kinda shit use but eh I'll change the naming later

	int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int wx = window->x;
	int wy = window->y + yoff;
	int ww = window->width;
	int wh = window->height;

	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_TRANS);
	gfx_SetTextTransparentColor(COL_TRANS);

	struct filename_t *files = NULL;
	uint8_t file_count = 0;
	switch (window->rodataoffset) {
		case 1:
			files = namelist_prgm;
			file_count = namelistsize_prgm;
			break;
		case 2:
			files = namelist_appvar;
			file_count = namelistsize_appvar;
			break;
	}

	int xmin = 70;
	int ymin = 2;

	if (selected) {
		bool button_prgm = cursor_in_rect(wx+1, wy, 60, 12);
		bool button_appvar = cursor_in_rect(wx+1, wy+12, 60, 12);
		if (button_prgm || button_appvar) shellcontext->cursoricon = CURSOR_ICON_FINGER;
		if (shellcontext->mousedown && !shellcontext->prev_mousedown_slowtimer) {
			outflag = outflag | 1<<0;
			if (button_prgm) window->rodataoffset = 1;
			if (button_appvar) window->rodataoffset = 2;
		}

		// Yes, this code draws graphics whether or not draw_contents is set
		//uint8_t buf = gfx_GetDraw();
		//gfx_SetDrawScreen();
		if (file_count != 0 && files) {
			int cx = xmin;
			int cy = ymin;
			for (int j = 0; j < file_count; j++) {
				if (cursor_in_rect(wx + cx - 2, wy + cy - 2, 80, 20)) {
					//gfx_SetColor(COL_GRAY);
					//gfx_Rectangle(wx + cx - 2, wy + cy - 2, 80, 20);
					//gfx_BlitRectangle(gfx_buffer, wx + cx - 2, wy + cy - 2, 80, 20);
					if (shellcontext->mousedown && !shellcontext->prev_mousedown_slowtimer) {
						switch (files[j].type) {
							case OS_TYPE_PROT_PRGM:
							case OS_TYPE_PRGM: {
								// Okay so toolchain v16 is coming out in a few days and this function below will finally work
								// The nightly seems to be working fine
								save_shell_data(shellcontext, (struct window_t*)((uint24_t*)window->userdata)[1]);
								static const char msg[] = "Hey!";
								gfx_End();
								os_RunPrgm(files[j].name, (void*)msg, sizeof msg, runshell);
								break;
							}
							default:
								break;
						}
					}
				} else {
					//gfx_SetColor(COL_WHITE);
					//gfx_Rectangle(wx + cx - 2, wy + cy - 2, 80, 20);
				}

				cx += 80;
				if (cx + 80 > ww) {
					cx = xmin;
					cy += 20;
				}
				if (cy + 32 > wh) {
					break;
				}

			}
		}
		//gfx_SetDraw(buf);
	}

	if (draw_contents) {
		void *freeram = NULL;
		gfx_SetColor(COL_GRAY);
		gfx_VertLine(wx+62, wy, wh-14);
		gfx_HorizLine(wx+2, wy+wh-14, ww-4);
		gfx_PrintStringXY("Programs", wx + 4, wy+2);
		gfx_HorizLine(wx+2, wy+12, 60);
		gfx_PrintStringXY("AppVars", wx + 4, wy+15);
		gfx_HorizLine(wx+2, wy+25, 60);
		os_ArcChk();
		gfx_SetTextXY(wx+4, wy+wh-11);
		gfx_PrintString("FLASH free: ");
		gfx_PrintUInt(os_TempFreeArc / 1000, 4);
		gfx_PrintString("K / RAM free: ");
		gfx_PrintUInt(os_MemChk(&freeram), 6);

//		ui_box(COL_GRAY, cx, cy, ww - cx + wx - 6, wh - cy + wy - 6, true);
		if (file_count != 0 && files) {
			int cx = xmin;
			int cy = ymin;
			for (int j = 0; j < file_count; j++) {
				gfx_TransparentSprite(ico_file, wx + cx, wy + cy);
				gfx_PrintStringXY(files[j].name, wx + cx + 20, wy + cy + 4);
				cx += 80;
				if (cx + 80 > ww) {
					cx = xmin;
					cy += 20;
				}
				if (cy + 32 > wh) {
					break;
				}

			}
		}
	}

	return outflag;
}

int exec_sysmon(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
	int outflag = 0;

	int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int wx = window->x;
	int wy = window->y + yoff;
	int ww = window->width;
	int wh = window->height;

	gfx_SetTextFGColor(COL_BLACK);
	gfx_SetTextBGColor(COL_TRANS);
	gfx_SetTextTransparentColor(COL_TRANS);

	if (draw_contents) {
		void *freeram = NULL;
		gfx_SetColor(COL_GRAY);
		gfx_SetTextXY(wx+4, wy+2);
		gfx_PrintString("RAM free: ");
		gfx_PrintUInt(os_MemChk(&freeram), 6);
		gfx_PrintString(" bytes");
		gfx_SetTextXY(wx+4, wy+12);
		gfx_PrintString("windows[");
		gfx_PrintUInt(MAX_WINDOW_NUM, MAX_WINDOW_NUM < 10 ? 1 : MAX_WINDOW_NUM < 100 ? 2 : MAX_WINDOW_NUM < 1000 ? 3 : 6);
		gfx_PrintString("] array: ");
		gfx_PrintUInt(sizeof(struct window_t) * MAX_WINDOW_NUM, 6);
		gfx_PrintString(" bytes");
	}

	return outflag;
}

// NOTE: Voblit!!! Please put the VBS interpreter in this function when you're done with it:
// int exec_vbscript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
// For now the return value is just: lsb is set to request full screen redraw
// Reference the other exec_* functions for reference on how they do their thing
