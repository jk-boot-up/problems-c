//// h
/* Returns the largest sum of k neighbouring numbers that are all different, or 0. All numbers are positive. */
long long maximum_subarray_sum(const int *nums, int n, int k);
//// v1
long long maximum_subarray_sum(const int *nums, int n, int k) {
    long long best = 0;
    for (int from = 0; from + k <= n; from++) {
        HashMap seen = {0};
        long long sum = 0;
        for (int i = from; i < from + k && map_add(&seen, nums[i]); i++) sum += nums[i];
        if (seen.size == k) best = lmax(best, sum);
        map_free(&seen);
    }
    return best;
}
//// v2
long long maximum_subarray_sum(const int *nums, int n, int k) {
    HashMap last = {0}; /* value -> its last index */
    long long sum = 0, best = 0;
    int from = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        int start = imax(from, imax(i - k + 1, (int)map_get(&last, nums[i], -1) + 1));
        while (from < start) sum -= nums[from++];
        map_put(&last, nums[i], i);
        if (i - from + 1 == k) best = lmax(best, sum);
    }
    map_free(&last);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(15, maximum_subarray_sum(INTS(1, 5, 4, 2, 9, 9, 9), 3));
    CHECK_INT(0, maximum_subarray_sum(INTS(4, 4, 4), 3));
    CHECK_INT(9, maximum_subarray_sum(INTS(9, 9), 1));
    CHECK_INT(12, maximum_subarray_sum(INTS(1, 2, 1, 5, 6), 3));
}
