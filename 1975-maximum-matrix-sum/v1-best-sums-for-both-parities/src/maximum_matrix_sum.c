#include "maximum_matrix_sum.h"

#include <limits.h>

#include "util.h"

long long max_matrix_sum(int m, int n, int matrix[m][n]) {
    long long even = 0, odd = LLONG_MIN / 2; /* largest sums with an even and an odd number of changed signs */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int x = matrix[r][c];
            long long next_even = lmax(even + x, odd - x);
            odd = lmax(odd + x, even - x);
            even = next_even;
        }
    }
    return even;
}
