#ifndef ZERO_ONE_MATRIX_H
#define ZERO_ONE_MATRIX_H

/* Writes to d the distance (in steps up, down, left and right) of each cell to the next 0. There is at least one 0. */
void update_matrix(int m, int n, int mat[m][n], int d[m][n]);

#endif
