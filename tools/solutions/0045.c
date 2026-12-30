//// h
/* nums[i] is the longest jump from place i. Returns the fewest jumps that reach the last place. */
int jump(const int *nums, int n);
//// v1
int jump(const int *nums, int n) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int i = 0; i < n; i++) dp[i] = INT_MAX;
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j <= imin(n - 1, i + nums[i]); j++) {
            dp[j] = imin(dp[j], dp[i] + 1);
        }
    }
    int jumps = dp[n - 1];
    free(dp);
    return jumps;
}
//// v2
int jump(const int *nums, int n) {
    int jumps = 0, end = 0, farthest = 0;
    for (int i = 0; i < n - 1; i++) {
        farthest = imax(farthest, i + nums[i]);
        if (i == end) {
            jumps++;
            end = farthest;
        }
    }
    return jumps;
}
//// test
TEST(example1) {
    CHECK_INT(2, jump(INTS(2, 3, 1, 1, 4)));
}

TEST(example2) {
    CHECK_INT(2, jump(INTS(2, 3, 0, 1, 4)));
}

TEST(already_there) {
    CHECK_INT(0, jump(INTS(0)));
}

TEST(one_step_each_time) {
    CHECK_INT(3, jump(INTS(1, 1, 1, 1)));
}
