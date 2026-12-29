//// h
/* Returns whether the n >= 1 numbers never fall or never rise. */
bool is_monotonic(const int *nums, int n);
//// v1
bool is_monotonic(const int *nums, int n) {
    int direction = cmp_int(&nums[n - 1], &nums[0]);
    for (int i = 1; i < n; i++) {
        int step = cmp_int(&nums[i], &nums[i - 1]);
        if (step != 0 && step != direction) return false;
    }
    return true;
}
//// v2
bool is_monotonic(const int *nums, int n) {
    bool rises = false, falls = false;
    for (int i = 1; i < n; i++) {
        rises |= nums[i] > nums[i - 1];
        falls |= nums[i] < nums[i - 1];
    }
    return !(rises && falls);
}
//// test
TEST(examples) {
    CHECK(is_monotonic(INTS(1, 2, 2, 3)));
    CHECK(is_monotonic(INTS(6, 5, 4, 4)));
    CHECK(!is_monotonic(INTS(1, 3, 2)));
    CHECK(is_monotonic(INTS(4)));
}
