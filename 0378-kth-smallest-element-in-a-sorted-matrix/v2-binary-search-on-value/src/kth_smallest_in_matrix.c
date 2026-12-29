#include "kth_smallest_in_matrix.h"

static int count_at_most(int n, int m[n][n], long long x) {
    int row = n - 1, col = 0, count = 0;
    while (row >= 0 && col < n) {
        if (m[row][col] <= x) {
            count += row + 1;
            col++;
        } else {
            row--;
        }
    }
    return count;
}

int kth_smallest(int n, int matrix[n][n], int k) {
    long long lo = matrix[0][0], hi = matrix[n - 1][n - 1];
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_at_most(n, matrix, mid) < k) lo = mid + 1; else hi = mid;
    }
    return (int)lo;
}
