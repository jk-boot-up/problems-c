#ifndef PATH_WITH_MINIMUM_EFFORT_H
#define PATH_WITH_MINIMUM_EFFORT_H

/*
 * The effort of a way is the largest difference of heights (1 to 1,000,000) between two neighbouring cells on it. Returns
 * the smallest effort of a way from the top left to the bottom right cell.
 */
int minimum_effort_path(int m, int n, int heights[m][n]);

#endif
