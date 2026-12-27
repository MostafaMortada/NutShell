/* ui.h */

#ifndef UI_H
#define UI_H

#include <keypadc.h>
#include <stdint.h>
#include <stdbool.h>

void ui_box(uint8_t color, int x, int y, int width, int height, bool inset);

void ditherscreen(uint8_t color);

#endif
