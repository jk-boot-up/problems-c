//// h
/* Returns the smallest sum on a path from the top left to the bottom right that only goes right or down. */
int min_path_sum(int m, int n, int grid[m][n]);
//// v1
int min_path_sum(int m, int n, int grid[m][n]) {
    int (*dp)[n] = xmalloc((size_t)m * sizeof *dp);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int best = (i == 0 && j == 0) ? 0 : INT_MAX;
            if (i > 0) best = imin(best, dp[i - 1][j]);
            if (j > 0) best = imin(best, dp[i][j - 1]);
            dp[i][j] = best + grid[i][j];
        }
    }
    int result = dp[m - 1][n - 1];
    free(dp);
    return result;
}
//// v2
int min_path_sum(int m, int n, int grid[m][n]) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) dp[j] = grid[0][0];
            else if (i == 0) dp[j] = dp[j - 1] + grid[i][j];
            else if (j == 0) dp[j] = dp[j] + grid[i][j];
            else dp[j] = imin(dp[j], dp[j - 1]) + grid[i][j];
        }
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
//// test
TEST(square) {
    CHECK_INT(7, min_path_sum(GRID(3, {1, 3, 1}, {1, 5, 1}, {4, 2, 1})));
}

TEST(wide) {
    CHECK_INT(12, min_path_sum(GRID(3, {1, 2, 3}, {4, 5, 6})));
}

TEST(single) {
    CHECK_INT(5, min_path_sum(GRID(1, {5})));
}
