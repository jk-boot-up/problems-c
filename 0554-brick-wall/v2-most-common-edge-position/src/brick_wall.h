#ifndef BRICK_WALL_H
#define BRICK_WALL_H

#include "vec.h"

/*
 * Each of the n rows of a wall lists the widths of its bricks; all rows are equally wide. A vertical line, not at the border,
 * crosses all bricks except where it runs along an edge. Returns the fewest bricks it can cross.
 */
int least_bricks(const Vec *wall, int n);

#endif
