#ifndef PACIFIC_ATLANTIC_WATER_FLOW_H
#define PACIFIC_ATLANTIC_WATER_FLOW_H

#include "vec.h"

/*
 * Water flows to neighbours that are not higher. Returns the cells [row, column] from which it reaches both the top or left
 * edge and the bottom or right edge. The caller frees them.
 */
Vec2 pacific_atlantic(int m, int n, int heights[m][n]);

#endif
