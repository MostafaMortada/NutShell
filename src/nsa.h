
#ifndef NSA_H
#define NSA_H

#include "defines.h"
#include "window.h"
#include <graphx.h>
#include <stdint.h>

void nsa_SetTextXY(struct window_t *window, int x, int y);
void nsa_PutS(struct window_t *window, char *str);

#endif
