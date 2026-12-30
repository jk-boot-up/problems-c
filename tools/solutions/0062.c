//// h
/* Returns the number of paths through an m x n grid from the top left to the bottom right that only go right or down. */
int unique_paths(int m, int n);
//// v1
int unique_paths(int m, int n) {
    long long result = 1;
    int k = imin(m, n) - 1, total = m + n - 2;
    for (int i = 1; i <= k; i++) {
        result = result * (total - k + i) / i;
    }
    return (int)result;
}
//// v2
int unique_paths(int m, int n) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int j = 0; j < n; j++) dp[j] = 1;
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) dp[j] += dp[j - 1];
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
//// test
TEST(counts) {
    CHECK_INT(28, unique_paths(3, 7));
    CHECK_INT(3, unique_paths(3, 2));
    CHECK_INT(1, unique_paths(1, 1));
    CHECK_INT(48620, unique_paths(10, 10));
}
