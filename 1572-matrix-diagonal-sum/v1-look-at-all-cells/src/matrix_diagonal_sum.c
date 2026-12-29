#include "matrix_diagonal_sum.h"

int diagonal_sum(int n, int mat[n][n]) {
    int sum = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (r == c || r + c == n - 1) sum += mat[r][c];
        }
    }
    return sum;
}
