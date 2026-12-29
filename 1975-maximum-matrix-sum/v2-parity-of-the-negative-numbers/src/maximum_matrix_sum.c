#include "maximum_matrix_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

long long max_matrix_sum(int m, int n, int matrix[m][n]) {
    long long sum = 0;
    int smallest = INT_MAX, negative = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            sum += abs(matrix[r][c]);
            smallest = imin(smallest, abs(matrix[r][c]));
            negative += matrix[r][c] < 0;
        }
    }
    return negative % 2 == 0 ? sum : sum - 2LL * smallest;
}
