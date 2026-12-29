#include "rectangle_area.h"

#include "util.h"

int compute_area(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
    int a = (ax2 - ax1) * (ay2 - ay1), b = (bx2 - bx1) * (by2 - by1);
    int w = imax(0, imin(ax2, bx2) - imax(ax1, bx1)); /* size of the overlap */
    int h = imax(0, imin(ay2, by2) - imax(ay1, by1));
    return a + b - w * h;
}
