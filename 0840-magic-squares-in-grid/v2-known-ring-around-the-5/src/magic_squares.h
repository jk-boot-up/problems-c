#ifndef MAGIC_SQUARES_H
#define MAGIC_SQUARES_H

/*
 * Returns the number of 3 x 3 parts that contain 1 to 9 once each with equal sums in all rows, columns and diagonals. All
 * numbers are from 0 to 15.
 */
int num_magic_squares_inside(int m, int n, int grid[m][n]);

#endif
