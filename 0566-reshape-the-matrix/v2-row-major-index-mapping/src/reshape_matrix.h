#ifndef RESHAPE_MATRIX_H
#define RESHAPE_MATRIX_H

#include <stdbool.h>

/*
 * Writes the numbers of the m x n matrix row by row into the r x c matrix out. Returns false and writes nothing if the
 * number of cells differs; the original matrix is the answer then.
 */
bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]);

#endif
