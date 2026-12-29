#ifndef K_WEAKEST_ROWS_H
#define K_WEAKEST_ROWS_H

/*
 * In each row, soldiers (1) stand in front of civilians (0). Writes to out the indices of the k rows with the fewest
 * soldiers, the weakest first; for equal numbers, the smaller index comes first.
 */
void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out);

#endif
