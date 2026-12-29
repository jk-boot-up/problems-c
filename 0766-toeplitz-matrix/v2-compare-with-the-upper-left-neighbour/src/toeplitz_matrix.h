#ifndef TOEPLITZ_MATRIX_H
#define TOEPLITZ_MATRIX_H

#include <stdbool.h>

/* Returns whether all numbers (>= 0) on each diagonal from the upper left to the lower right are equal. */
bool is_toeplitz_matrix(int m, int n, int matrix[m][n]);

#endif
