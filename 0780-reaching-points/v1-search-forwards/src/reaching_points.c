#include "reaching_points.h"

#include <stdbool.h>

bool reaching_points(int sx, int sy, int tx, int ty) {
    if (sx > tx || sy > ty) return false;
    if (sx == tx && sy == ty) return true;
    return reaching_points(sx + sy, sy, tx, ty) || reaching_points(sx, sx + sy, tx, ty);
}
