//// h
/* Returns the largest (nums[i] - nums[j]) * nums[k] with i < j < k, or 0 if all are negative. n >= 3. */
long long maximum_triplet_value(const int *nums, int n);
//// v1
long long maximum_triplet_value(const int *nums, int n) {
    int *after = xcalloc((size_t)n + 1, sizeof *after), before = nums[0]; /* after[i]: largest number from i on */
    for (int i = n - 1; i >= 0; i--) after[i] = imax(after[i + 1], nums[i]);
    long long best = 0;
    for (int j = 1; j < n - 1; j++) {
        best = lmax(best, (long long)(before - nums[j]) * after[j + 1]);
        before = imax(before, nums[j]);
    }
    free(after);
    return best;
}
//// v2
long long maximum_triplet_value(const int *nums, int n) {
    long long best = 0;
    int max = 0, difference = 0;
    for (int i = 0; i < n; i++) {
        best = lmax(best, (long long)difference * nums[i]);
        difference = imax(difference, max - nums[i]);
        max = imax(max, nums[i]);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(77, maximum_triplet_value(INTS(12, 6, 1, 2, 7)));
    CHECK_INT(133, maximum_triplet_value(INTS(1, 10, 3, 4, 19)));
    CHECK_INT(0, maximum_triplet_value(INTS(1, 2, 3)));
    CHECK_INT(999999000000, maximum_triplet_value(INTS(1000000, 1, 1000000)));
}
