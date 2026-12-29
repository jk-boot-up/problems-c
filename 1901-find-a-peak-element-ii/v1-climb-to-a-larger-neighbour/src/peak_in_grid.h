#ifndef PEAK_IN_GRID_H
#define PEAK_IN_GRID_H

/*
 * Writes row and column of a cell to out that is larger than all its neighbours up, down, left and right. Neighbours are
 * never equal.
 */
void find_peak_grid(int m, int n, int mat[m][n], int out[2]);

#endif
