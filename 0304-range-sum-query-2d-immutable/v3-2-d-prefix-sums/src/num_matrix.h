#ifndef NUM_MATRIX_H
#define NUM_MATRIX_H

/* A matrix that never changes and answers questions for sums. Release it with num_matrix_free. */
typedef struct NumMatrix NumMatrix;

/* Works with a copy of the matrix. */
NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]);
/* Returns the sum of the rectangle with the corners (row1, col1) and (row2, col2). */
int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2);
void num_matrix_free(NumMatrix *a);

#endif
