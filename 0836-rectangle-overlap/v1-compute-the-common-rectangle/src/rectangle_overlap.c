#include "rectangle_overlap.h"

#include <stdbool.h>

#include "util.h"

bool is_rectangle_overlap(const int rec1[4], const int rec2[4]) {
    int left = imax(rec1[0], rec2[0]), right = imin(rec1[2], rec2[2]);
    int bottom = imax(rec1[1], rec2[1]), top = imin(rec1[3], rec2[3]);
    return left < right && bottom < top;
}
