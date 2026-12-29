//// h
/* Returns the smallest possible difference between the highest and the lowest of k chosen scores. */
int minimum_difference(const int *nums, int n, int k);
//// v1
int minimum_difference(const int *nums, int n, int k) {
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int low = nums[i], high = nums[j], inside = 0;
            if (high < low || high - low >= best) continue;
            for (int l = 0; l < n; l++) inside += low <= nums[l] && nums[l] <= high;
            if (inside >= k) best = high - low;
        }
    }
    return best;
}
//// v2
int minimum_difference(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n), best = INT_MAX;
    sort_ints(sorted, n);
    for (int i = k - 1; i < n; i++) best = imin(best, sorted[i] - sorted[i - k + 1]);
    free(sorted);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(0, minimum_difference(INTS(90), 1));
    CHECK_INT(2, minimum_difference(INTS(9, 4, 1, 7), 2));
    CHECK_INT(5, minimum_difference(INTS(9, 4, 1, 7), 3));
}
