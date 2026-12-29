#ifndef AS_FAR_FROM_LAND_H
#define AS_FAR_FROM_LAND_H

/*
 * Returns the largest distance (steps left, right, up, down) of a water cell (0) to its nearest land cell (1), or -1 if
 * there is only water or only land.
 */
int max_distance(int n, int grid[n][n]);

#endif
