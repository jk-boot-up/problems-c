#include "matrix_diagonal_sum.h"

int diagonal_sum(int n, int mat[n][n]) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += mat[i][i];
        if (i != n - 1 - i) sum += mat[i][n - 1 - i];
    }
    return sum;
}
