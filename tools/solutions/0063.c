//// h
/* Returns the number of right/down paths from the top left to the bottom right that avoid the cells with a 1. */
int unique_paths_with_obstacles(int m, int n, int grid[m][n]);
//// v1
static int ways(int m, int n, int grid[m][n], int r, int c) {
    if (r < 0 || c < 0 || grid[r][c] == 1) return 0;
    if (r == 0 && c == 0) return 1;
    return ways(m, n, grid, r - 1, c) + ways(m, n, grid, r, c - 1);
}

int unique_paths_with_obstacles(int m, int n, int grid[m][n]) {
    return ways(m, n, grid, m - 1, n - 1);
}
//// v2
int unique_paths_with_obstacles(int m, int n, int grid[m][n]) {
    int *dp = xcalloc((size_t)n, sizeof *dp);
    dp[0] = 1;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) dp[j] = 0;
            else if (j > 0) dp[j] += dp[j - 1];
        }
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
//// test
TEST(centre_obstacle) {
    CHECK_INT(2, unique_paths_with_obstacles(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0})));
}

TEST(blocked_start) {
    CHECK_INT(0, unique_paths_with_obstacles(GRID(1, {1})));
}

TEST(column) {
    CHECK_INT(1, unique_paths_with_obstacles(GRID(2, {0, 1}, {0, 0})));
}
