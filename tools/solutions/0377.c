//// h
/* Returns the number of sequences of the given different positive numbers, each usable many times, with the sum target. */
int combination_sum4(const int *nums, int n, int target);
//// v1
static int count(const int *nums, int n, int rest, int *memo) {
    if (rest == 0) return 1;
    if (memo[rest] >= 0) return memo[rest];
    int ways = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] <= rest) ways += count(nums, n, rest - nums[i], memo);
    }
    return memo[rest] = ways;
}

int combination_sum4(const int *nums, int n, int target) {
    int *memo = xmalloc((size_t)(target + 1) * sizeof *memo);
    for (int i = 0; i <= target; i++) memo[i] = -1; /* not known yet */
    int result = count(nums, n, target, memo);
    free(memo);
    return result;
}
//// v2
int combination_sum4(const int *nums, int n, int target) {
    unsigned *ways = xcalloc((size_t)target + 1, sizeof *ways); /* unused values may be too large; unsigned ones wrap around */
    ways[0] = 1;
    for (int t = 1; t <= target; t++) {
        for (int i = 0; i < n; i++) {
            if (nums[i] <= t) ways[t] += ways[t - nums[i]];
        }
    }
    int result = (int)ways[target];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(7, combination_sum4(INTS(1, 2, 3), 4));
    CHECK_INT(0, combination_sum4(INTS(9), 3));
    CHECK_INT(1, combination_sum4(INTS(1), 1));
    CHECK_INT(181997601, combination_sum4(INTS(1, 2, 3), 32));
    CHECK_INT(1132436852, combination_sum4(INTS(2, 1, 3), 35));
}
//// sub
Some unused intermediate values can overflow an `int`; Java's wrap-around arithmetic is exact => Some unused intermediate values are too large for an `int`; the wrap-around arithmetic of `unsigned` is exact
