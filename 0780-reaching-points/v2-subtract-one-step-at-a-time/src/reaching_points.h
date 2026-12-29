#ifndef REACHING_POINTS_H
#define REACHING_POINTS_H

#include <stdbool.h>

/* A step goes from (x, y) to (x + y, y) or (x, x + y). Returns whether (tx, ty) can be reached from (sx, sy); all are >= 1. */
bool reaching_points(int sx, int sy, int tx, int ty);

#endif
