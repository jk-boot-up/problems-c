#ifndef PATH_WITH_MAXIMUM_GOLD_H
#define PATH_WITH_MAXIMUM_GOLD_H

/*
 * A path starts at any cell, goes left, right, up or down, and enters neither a cell with 0 nor a cell twice. Returns the
 * largest possible sum. The grid (at most 25 cells with gold) is the same afterwards.
 */
int get_maximum_gold(int m, int n, int grid[m][n]);

#endif
