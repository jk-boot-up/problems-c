#ifndef SEARCH2_D_MATRIX_H
#define SEARCH2_D_MATRIX_H

#include <stdbool.h>

/* The matrix is sorted when it is read row by row. Returns whether it contains target. */
bool search_matrix(int m, int n, int matrix[m][n], int target);

#endif
