//// h
/* A number can be doubled up to k <= 15 times in all. Returns the largest possible OR of all numbers. */
long long maximum_or(const int *nums, int n, int k);
//// v1
long long maximum_or(const int *nums, int n, int k) {
    int *suffix = xcalloc((size_t)n + 1, sizeof *suffix), prefix = 0; /* OR of all numbers from and before each index */
    long long best = 0;
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] | nums[i];
    for (int i = 0; i < n; i++) {
        best = lmax(best, prefix | (long long)nums[i] << k | suffix[i + 1]);
        prefix |= nums[i];
    }
    free(suffix);
    return best;
}
//// v2
long long maximum_or(const int *nums, int n, int k) {
    int all = 0, twice = 0; /* bits that occur, and that occur at least twice */
    long long best = 0;
    for (int i = 0; i < n; i++) {
        twice |= all & nums[i];
        all |= nums[i];
    }
    for (int i = 0; i < n; i++) best = lmax(best, twice | (all ^ nums[i]) | (long long)nums[i] << k);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(30, maximum_or(INTS(12, 9), 1));
    CHECK_INT(35, maximum_or(INTS(8, 1, 2), 2));
    CHECK_INT(32768000000000, maximum_or(INTS(1000000000), 15));
}
