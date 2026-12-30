//// h
/* Returns the largest sum of values no two of which are neighbours. */
int rob(const int *nums, int n);
//// v1
int rob(const int *nums, int n) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* dp[i] = best using the first i houses */
    dp[1] = nums[0];
    for (int i = 2; i <= n; i++) {
        dp[i] = imax(dp[i - 1], dp[i - 2] + nums[i - 1]);
    }
    int best = dp[n];
    free(dp);
    return best;
}
//// v2
int rob(const int *nums, int n) {
    int prev2 = 0, prev1 = 0;
    for (int i = 0; i < n; i++) {
        int cur = imax(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}
//// test
TEST(examples) {
    CHECK_INT(4, rob(INTS(1, 2, 3, 1)));
    CHECK_INT(12, rob(INTS(2, 7, 9, 3, 1)));
}

TEST(skip_two) {
    CHECK_INT(4, rob(INTS(2, 1, 1, 2)));
}

TEST(single) {
    CHECK_INT(5, rob(INTS(5)));
}
