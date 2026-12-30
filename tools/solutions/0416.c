//// h
/* Returns whether the positive values can be split into two groups with equal sums. */
bool can_partition(const int *nums, int n);
//// v1
static bool reach(const int *nums, int n, int i, int left) {
    if (left == 0) return true;
    if (left < 0 || i == n) return false;
    return reach(nums, n, i + 1, left - nums[i]) || reach(nums, n, i + 1, left);
}

bool can_partition(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    return total % 2 == 0 && reach(nums, n, 0, total / 2);
}
//// v2
bool can_partition(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (total % 2 == 1) return false;
    int target = total / 2;
    bool *can = xcalloc((size_t)target + 1, sizeof *can); /* can[s]: some values add up to s */
    can[0] = true;
    for (int i = 0; i < n; i++) {
        for (int s = target; s >= nums[i]; s--) can[s] |= can[s - nums[i]];
    }
    bool result = can[target];
    free(can);
    return result;
}
//// test
TEST(examples) {
    CHECK(can_partition(INTS(1, 5, 11, 5)));
    CHECK(!can_partition(INTS(1, 2, 3, 5)));
    CHECK(!can_partition(INTS(1)));
}
