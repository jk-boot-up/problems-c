#ifndef SHORTEST_PATH_OBSTACLES_H
#define SHORTEST_PATH_OBSTACLES_H

/*
 * Cells are 0 (free) or 1 (obstacle); up to k obstacles can be removed on the way. Returns the fewest steps from the upper
 * left to the lower right cell, or -1.
 */
int shortest_path(int m, int n, int grid[m][n], int k);

#endif
