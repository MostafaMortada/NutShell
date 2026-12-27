/* utils.c */

#include "utils.h"

bool point_in_rect(int px, int py, int rx, int ry, int width, int height) {
	return
		px >= rx &&
		px < rx + width &&
		py >= ry &&
		py < ry + height;
}

struct bounds_t limit_box(int x, int y, int width, int height) {
	int minx = x;
	minx = minx < 0 ? 0 : minx > 320 ? 320 : minx;
	int miny = y;
	miny = miny < 0 ? 0 : miny > 240 ? 240 : miny;
	int maxx = x + width;
	maxx = maxx < 0 ? 0 : maxx > 320 ? 320 : maxx;
	int maxy = y + height;
	maxy = maxy < 0 ? 0 : maxy > 240 ? 240 : maxy;
	return (struct bounds_t){minx, miny, maxx-minx, maxy-miny};
}
