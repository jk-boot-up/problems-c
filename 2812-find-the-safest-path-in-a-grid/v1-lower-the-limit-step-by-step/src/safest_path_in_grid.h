#ifndef SAFEST_PATH_IN_GRID_H
#define SAFEST_PATH_IN_GRID_H

/*
 * The cells with 1 contain thieves. The safeness of a path is its smallest distance (in steps) to a thief. Returns the
 * largest safeness of a path from the top left to the bottom right cell. There is at least one thief.
 */
int maximum_safeness_factor(int n, int grid[n][n]);

#endif
