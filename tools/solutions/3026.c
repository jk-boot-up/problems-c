//// h
/*
 * Returns the largest sum of a contiguous part whose first and last number differ by exactly k (k >= 1), or 0 if there is
 * none.
 */
long long maximum_subarray_sum(const int *nums, int n, int k);
//// v1
long long maximum_subarray_sum(const int *nums, int n, int k) {
    long long best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (llabs((long long)nums[i] - nums[j]) == k) best = lmax(best, sum);
        }
    }
    return best == LLONG_MIN ? 0 : best;
}
//// v2
long long maximum_subarray_sum(const int *nums, int n, int k) {
    HashMap before = {0}; /* first value -> smallest prefix sum in front of it */
    long long sum = 0, best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long x = nums[i], firsts[] = {x - k, x + k};
        map_put(&before, x, lmin(map_get(&before, x, sum), sum));
        sum += x;
        for (int f = 0; f < 2; f++) {
            const long long *prefix = map_find(&before, firsts[f]);
            if (prefix) best = lmax(best, sum - *prefix);
        }
    }
    map_free(&before);
    return best == LLONG_MIN ? 0 : best;
}
//// test
TEST(examples) {
    CHECK_INT(11, maximum_subarray_sum(INTS(1, 2, 3, 4, 5, 6), 1));
    CHECK_INT(11, maximum_subarray_sum(INTS(-1, 3, 2, 4, 5), 3));
    CHECK_INT(-6, maximum_subarray_sum(INTS(-1, -2, -3, -4), 2));
    CHECK_INT(0, maximum_subarray_sum(INTS(1, 5), 1));
}
