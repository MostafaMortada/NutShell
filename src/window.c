/* window.c */

#include "window.h"
#include "defines.h"
#include <graphx.h>
#include <keypadc.h>
#include <fileioc.h>
#include "ui.h"

const gfx_sprite_t *icons[] = {
	NULL,
	ico_1,
	ico_2,
	ico_3,
	ico_4,
	ico_5,
	ico_6,
	ico_7,
	ico_8,
	ico_9,
	ico_10,
	ico_11,
	ico_12,
	ico_13,
	ico_14,
	ico_15,
	ico_16
};

/*int create_window_struct(char *title, int width, int height) {
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) {
			struct window_t *window = &windows[i];
			window->title = title;
			window->x = (GFX_LCD_WIDTH - width) / 2;
			window->y = (GFX_LCD_HEIGHT - 28 - WINTITLE_HEIGHT - height) / 2;
			window->width = width;
			window->height = height;
			window->data = "Blank window";
			window->dataoffset = 0;
			window->bordered = true;
			window->fullscreen = false;
			window->resizable = true;
			return i;
		}
	}
	return -1;
}*/

int new_window(struct window_t *windows, const char *title, int width, int height) {
	int index = MAX_WINDOW_NUM - 1;
	for (int i = 0; i < MAX_WINDOW_NUM; i++) {
		if (!windows[i].active) {
			struct window_t *window = &windows[i];
			window->active = true;
			window->title = title;
			window->x = (GFX_LCD_WIDTH - width) / 2;
			window->y = (GFX_LCD_HEIGHT - 28 - WINTITLE_HEIGHT - height) / 2;
			window->width = width;
			window->height = height;
			window->data = U8("Blank window");
			window->dataoffset = 0;
			window->bordered = true;
			window->fullscreen = false;
			window->resizable = true;
			index = i;
			break;
		}
	}
	bring_to_front(windows, index);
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
	if (fullscreen) {
		if (window->fullscreen) return false;
		window->oldx      = window->x;
		window->oldy      = window->y;
		window->oldwidth  = window->width;
		window->oldheight = window->height;
		window->x         = 0;
		window->y         = 0;
		window->width     = GFX_LCD_WIDTH;
		window->height    = GFX_LCD_HEIGHT - 28 - (window->bordered ? WINTITLE_HEIGHT : 0);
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

bool draw_window(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents, struct filename_t *files, int file_count) {
	bool full_redraw = false;
	if (window == NULL) return false;
	gfx_SetClipRegion(0, 0, 320, 240);
	gfx_SetTextConfig(gfx_text_clip);
	int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int wx = window->x;
	int wy = window->y;
	int ww = window->width;
	int wh = window->height;
	if (draw_contents) {
		gfx_SetTextFGColor(COL_WHITE);
		gfx_SetTextBGColor(255);
		gfx_SetTextTransparentColor(255);

		gfx_SetColor(COL_WHITE);
		gfx_FillRectangle(wx, wy + yoff, ww, wh);

		if (window->bordered) {
			gfx_SetColor(spr_titlebar_middle->data[0]);
			gfx_Rectangle(wx, wy + yoff - 1, ww, wh + 1);
			gfx_Rectangle(wx+1, wy + yoff - 1, ww - 2, wh);

//			ui_box(5 - (selected ? 1 : 0), wx, wy, ww, WINTITLE_HEIGHT, false);

			{
				int x = wx + spr_titlebar_left_width;
				int wid = ww - spr_titlebar_left_width - spr_titlebar_right_width + 1;
				for (int o = 0; o < spr_titlebar_middle_height; o++) {
					gfx_SetColor(spr_titlebar_middle->data[o]);
					gfx_HorizLine(x, wy + o, wid);
				}
			}

			gfx_TransparentSprite(spr_titlebar_left, wx, wy);
			gfx_TransparentSprite(spr_titlebar_right, wx + ww - spr_titlebar_right_width, wy);

			gfx_SetTextFGColor(selected ? COL_WHITE : COL_GRAY);
			gfx_PrintStringXY(window->title, wx + 4, wy + 4);
			gfx_SetTextFGColor(COL_WHITE);

		}
		//ui_box(COL_GRAY, wx, wy + yoff, ww, wh, false);

		if (window->resizable && !window->fullscreen) {
			gfx_TransparentSprite(spr_resizewindow, wx + ww - spr_resizewindow_width, wy + wh + yoff - spr_resizewindow_height);
		}
	}
	gfx_SetTextFGColor(COL_BLACK);
	if (!draw_contents && !selected) return false;

	int outflag = exec_pistascript(window, shellcontext, selected, draw_contents);
	if (outflag & 1<<0) {
		return true;
	}

	return false;

	if (window->data != NULL) {
		int linestart = wx + 4;
		int top = wy + 4 + yoff;
		int cx = linestart;
		int cy = top;
		int i = window->dataoffset;
		bool text_bold = false;
		bool text_italics = false;
		bool text_underline = false;
		bool inbut = false;
		int xbut, ybut, offbut, offatbst, offtobt, buttontype;
		int newlinesize = 10;
		//char wd[256] = "/"; // working directory
		gfx_SetClipRegion(wx + 2, wy, wx + ww - 2, wy + wh + yoff);
		for(;;) {
			if (window->data[i] == 0) {
				break;
			} else {
				switch (window->data[i]) {
					case 1: {
						i++;
						const gfx_sprite_t *icon = icons[(int)(window->data[i])]; //(gfx_sprite_t*)NtShIcon_appvar[window->data[i]];
						if (draw_contents) gfx_TransparentSprite(icon, cx, cy);
						cx += icon->width;
						linestart += icon->width;
						break;
					}
					case 2:
						text_bold = false;
						text_italics = false;
						text_underline = false;
						break;
					case 3:
						text_bold = !text_bold;
						break;
					case 4:
						text_italics = !text_italics;
						break;
					case 5:
						text_underline = !text_underline;
						break;
					case 0x0B:
						buttontype = 1;
						goto buttonstart;
					case 6:
						buttontype = 2;
					buttonstart:
						inbut = true;
						cy += 4;
						cx += 4;
						xbut = cx;
						ybut = cy;
						offatbst = i;
						offbut = 0;
						i++;
						offtobt = window->data[i];
						newlinesize = 20;
						break;
					case 7:
						if (inbut) {
							bool mousehover = false;
							if (selected) mousehover =
								shellcontext->cursorx > xbut-4 &&
								shellcontext->cursory > ybut-4 &&
								shellcontext->cursorx < xbut-4 + GLYPH_WIDTH * (offbut-1) + 8 &&
								shellcontext->cursory < ybut-4 + 16;
							//if (draw_contents) ui_box(COL_GRAY, xbut-4, ybut-4, cx - xbut + 8, cy - ybut + 16, false);
							if (draw_contents) { gfx_SetColor(COL_GRAY); gfx_Rectangle(xbut-4, ybut-4, cx - xbut + 8, cy - ybut + 16); }
							cx = xbut;
							cy = ybut;
							i = offatbst + 1;
							inbut = false;
							if (!draw_contents && selected && mousehover) {
								shellcontext->cursoricon = 1;
							}
							if (!draw_contents && selected && mousehover && shellcontext->mousedown && !shellcontext->prev_mousedown_slowtimer) {
								int p = 0;
								int zerocount = 0;
								for (;;) {
									if (window->data[p] == 0) zerocount++;
									if (zerocount == offtobt - 1) {break;}
									p++;
								}
								if (p != 0) p++;
								full_redraw = true;
								if (buttontype == 1) goto execshcmd;
								window->dataoffset = p;
							}
						} else {
							cy -= 4;
							cx += 4;
						}
						break;
					case 0x0C:
					execshcmd:
					{
						uint8_t cmd;
						if (cx != xbut || cy != ybut) {
							i++;
							cmd = window->data[i];
						} else {
							cmd = offtobt;
						}
						break;
					}
					case '\n':
						cx = linestart;
						cy += newlinesize;
						newlinesize = 10;
						break;
					/*case ' ': {
						int l = 1;
						while (window->data[i+l] != 0 && window->data[i+l] != ' ') {
							l++;
						}
						if (cx + l * GLYPH_WIDTH - 8 > wx + ww - 8) {
							cx = linestart;
							cy += 10;
						} else if (cx != linestart) {
							gfx_SetTextXY(cx, cy);
							gfx_PrintChar(' ');
							cx += GLYPH_WIDTH;
						}
						break;
					}*/
					case '\t':
						cx += 48;
						break;
					case 0x80:
						break;
					case 0x81: {
						if (draw_contents) {
							cx = linestart + 64;
							cy = top + 16;
							ui_box(COL_GRAY, cx, cy, ww - cx + wx - 6, wh - cy + wy - 6, true);
							cx += 4;
							cy += 4;
							int j = 0;
							for (;;) {
								gfx_TransparentSprite(icons[4], cx, cy);
								gfx_PrintStringXY(files[j].name, cx + 20, cy + 4);
								cx += 80;
								if (cx + 80 > linestart + ww) {
									cx = linestart + 68;
									cy += 20;
								}
								if (cy + 40 > top + wh) {
									break;
								}
								j++;
								if (j >= file_count) break;
							}
						}
						break;
					}
					default:
						if (draw_contents && !inbut) {
							if (text_italics) {
								for (int o = 0; o < 8; o+=2) {
									gfx_SetClipRegion(wx + 2, cy+o, wx+ww-2, cy+o+2);
									if (text_bold) {
										gfx_SetTextXY(cx+2-(o>>1), cy);
										gfx_PrintChar(window->data[i]);
									}
									gfx_SetTextXY(cx+1-(o>>1), cy);
									gfx_PrintChar(window->data[i]);
								}
								gfx_SetClipRegion(wx + 2, wy, wx + ww - 2, wy + wh + yoff);
							} else {
								if (text_bold) {
									gfx_SetTextXY(cx+1, cy);
									gfx_PrintChar(window->data[i]);
								}
								gfx_SetTextXY(cx, cy);
								gfx_PrintChar(window->data[i]);
							}
							if (text_underline) {
								gfx_SetColor(COL_WHITE);
								gfx_HorizLine(cx, cy + 8, GLYPH_WIDTH);
							}
						}
						//cx += GLYPH_WIDTH;
						cx += gfx_GetCharWidth(window->data[i]);
						break;
				}
				if (cx > wx + ww - 8 && !inbut) {
					cx = linestart;
					cy += newlinesize;
				}
				if (cy > top + wh - 10) {
					break;
				}
				i++;
				if (inbut) offbut++;
			}
		}
		gfx_SetClipRegion(0, 0, 320, 240);
		gfx_SetTextConfig(gfx_text_noclip);
	}
	return full_redraw;
}

int exec_pistascript(struct window_t *window, struct context_t *shellcontext, bool selected, bool draw_contents) {
	int outflag = 0;

	int yoff = window->bordered ? WINTITLE_HEIGHT : 0;
	int wx = window->x;
	int wy = window->y + yoff;
	int ww = window->width;
	int wh = window->height;

	// Bounding box
	int bbx = 4;
	int bby = 2;
	int bbw = ww - 8;
	int bbh = wh - 2;

	int cx = 0;
	int cy = 0;

	if (!window->data) return 1;

	bool text_bold = false;
	bool text_ital = false;
	bool text_uline = false;

	int mainsection = 0;

	int i = window->dataoffset;
	for (;;) {
		if (window->data[i] == PS_END) {
			break;
		} else {
			gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
			switch (window->data[i]) {
				case PS_SECTION:
					window->dataoffset = i;
					i++;
					break;
				case PS_SETWINDOWDIM:
					window->width = window->data[i + 1] + window->data[i + 2] * 256;
					window->height = window->data[i + 3];
					i += 3;
					break;
				case PS_SETWINDOWTITLE:
					window->title = (char*)(window->data + i + 1);
					break;
				case PS_CENTERWINDOW:
					window->x = (GFX_LCD_WIDTH - window->width) / 2;
					window->y = (GFX_LCD_HEIGHT - 28 - WINTITLE_HEIGHT - window->height) / 2;
					break;
				case PS_ICON:
					i++;
					const gfx_sprite_t *icon = icons[(int)(window->data[i])];
					if (draw_contents) gfx_TransparentSprite(icon, gfx_GetTextX(), gfx_GetTextY());
					cx += icon->width;
					break;
				case PS_TEXT:
					i++;
					do {
						if (cx + gfx_GetCharWidth(window->data[i]) > bbx + bbw) {
							cx = 0;
							cy += 10;
							gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
						}
						if (cy + 10 > bby + bbh) {
							break;
						}
						gfx_PrintChar(window->data[i]);
						if (text_bold) {
							gfx_SetTextXY(gfx_GetTextX() - gfx_GetCharWidth(window->data[i]) + 1, gfx_GetTextY());
							gfx_PrintChar(window->data[i]);
							//gfx_SetTextXY(gfx_GetTextX() + 1, gfx_GetTextY());
						}
						cx += gfx_GetCharWidth(window->data[i]);
						i++;
					} while (window->data[i] != 0);
					text_bold = false;
					text_ital = false;
					text_uline = false;
					break;
				case PS_BOLD:
					text_bold = !text_bold;
					break;
				default:
					break;
			}
		}

		if (cx + gfx_GetCharWidth(window->data[i]) > bbx + bbw) {
			cx = 0;
			cy += 10;
			gfx_SetTextXY(wx + bbx + cx, wy + bby + cy);
		}
		i++;
	}

	return outflag;
}
