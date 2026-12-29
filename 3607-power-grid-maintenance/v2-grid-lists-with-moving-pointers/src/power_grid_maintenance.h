#ifndef POWER_GRID_MAINTENANCE_H
#define POWER_GRID_MAINTENANCE_H

#include "vec.h"

/*
 * The m connections link power stations 1 to c into grids. The query {2, x} switches station x off. {1, x} asks who does the
 * maintenance of x: x itself, or if it is off the smallest running station of its grid, or -1. Returns all answers.
 */
Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count);

#endif
