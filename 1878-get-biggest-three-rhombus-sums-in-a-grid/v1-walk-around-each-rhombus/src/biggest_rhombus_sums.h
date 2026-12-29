#ifndef BIGGEST_RHOMBUS_SUMS_H
#define BIGGEST_RHOMBUS_SUMS_H

#include "vec.h"

/*
 * A rhombus has its corners above, below, left and right of a center, all at the same distance (0 is a single cell); its sum
 * covers only the border. Returns the three largest different sums, or all if there are fewer, in descending order. The
 * caller frees them.
 */
Vec get_biggest_three(int m, int n, int grid[m][n]);

#endif
