#ifndef SKYLINE_H
#define SKYLINE_H

#include "vec.h"

/*
 * Each building is {left, right, height}; the buildings are sorted by left. Returns the points {x, height} at which the
 * height of the skyline changes, from left to right.
 */
Vec2 get_skyline(int (*buildings)[3], int n);

#endif
