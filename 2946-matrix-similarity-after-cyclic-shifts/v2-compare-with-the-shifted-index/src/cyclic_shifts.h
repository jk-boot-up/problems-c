#ifndef CYCLIC_SHIFTS_H
#define CYCLIC_SHIFTS_H

#include <stdbool.h>

/*
 * In each of k steps, the rows with an even index are shifted by one to the left and the others to the right, cyclically.
 * Returns whether the matrix is the same in the end.
 */
bool are_similar(int m, int n, int mat[m][n], int k);

#endif
