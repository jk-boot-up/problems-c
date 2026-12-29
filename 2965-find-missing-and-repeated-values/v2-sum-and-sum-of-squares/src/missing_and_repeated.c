#include "missing_and_repeated.h"

void find_missing_and_repeated_values(int n, int grid[n][n], int out[2]) {
    long long d = 0, q = 0; /* repeated - missing, and the difference of their squares */
    for (int i = 0; i < n * n; i++) {
        long long x = grid[i / n][i % n], expected = i + 1;
        d += x - expected;
        q += x * x - expected * expected;
    }
    long long sum = q / d;
    out[0] = (int)((sum + d) / 2);
    out[1] = (int)((sum - d) / 2);
}
