//// h
/* The values stand in a circle. Returns the largest sum of values no two of which are neighbours. */
int rob(const int *nums, int n);
//// v1
static int best(const int *nums, int from, int end) {
    if (from >= end) return 0;
    return imax(nums[from] + best(nums, from + 2, end), best(nums, from + 1, end));
}

int rob(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(best(nums, 0, n - 1), best(nums, 1, n));
}
//// v2
static int rob_line(const int *nums, int lo, int hi) {
    int prev2 = 0, prev1 = 0;
    for (int i = lo; i <= hi; i++) {
        int cur = imax(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int rob(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(rob_line(nums, 0, n - 2), rob_line(nums, 1, n - 1));
}
//// test
TEST(examples) {
    CHECK_INT(3, rob(INTS(2, 3, 2)));
    CHECK_INT(4, rob(INTS(1, 2, 3, 1)));
    CHECK_INT(3, rob(INTS(1, 2, 3)));
    CHECK_INT(5, rob(INTS(5)));
}
