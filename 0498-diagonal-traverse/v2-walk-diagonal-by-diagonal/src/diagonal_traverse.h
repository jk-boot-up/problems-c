#ifndef DIAGONAL_TRAVERSE_H
#define DIAGONAL_TRAVERSE_H

/*
 * Goes along the diagonals of the matrix, the first one to the upper right, the next one to the lower left, and so on.
 * Writes all m * n numbers in this order to out.
 */
void find_diagonal_order(int m, int n, int mat[m][n], int *out);

#endif
