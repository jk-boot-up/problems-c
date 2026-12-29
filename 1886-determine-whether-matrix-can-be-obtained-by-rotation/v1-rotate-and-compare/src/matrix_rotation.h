#ifndef MATRIX_ROTATION_H
#define MATRIX_ROTATION_H

#include <stdbool.h>

/* Returns whether the matrix gives the target after some number of turns by 90 degrees. */
bool find_rotation(int n, int mat[n][n], int target[n][n]);

#endif
