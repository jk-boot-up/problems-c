#ifndef CYCLES_IN_GRID_H
#define CYCLES_IN_GRID_H

#include <stdbool.h>

/* Returns whether some cells with equal letters form a cycle of side by side cells. */
bool contains_cycle(int m, int n, char grid[m][n + 1]);

#endif
