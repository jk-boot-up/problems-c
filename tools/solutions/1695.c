//// h
/* Returns the largest sum of a contiguous part whose numbers (1 to 10,000) are all different. */
int maximum_unique_subarray(const int *nums, int n);
//// v1
int maximum_unique_subarray(const int *nums, int n) {
    int best = 0;
    for (int from = 0; from < n; from++) {
        HashMap seen = {0};
        int sum = 0;
        for (int i = from; i < n && map_add(&seen, nums[i]); i++) sum += nums[i];
        best = imax(best, sum);
        map_free(&seen);
    }
    return best;
}
//// v2
int maximum_unique_subarray(const int *nums, int n) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), *after = xcalloc(10001, sizeof *after); /* after: last index + 1 */
    int best = 0, from = 0;
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + nums[i];
        from = imax(from, after[nums[i]]);
        best = imax(best, prefix[i + 1] - prefix[from]);
        after[nums[i]] = i + 1;
    }
    free(prefix);
    free(after);
    return best;
}
//// v3
int maximum_unique_subarray(const int *nums, int n) {
    HashMap window = {0};
    int sum = 0, best = 0, from = 0;
    for (int i = 0; i < n; i++) {
        while (!map_add(&window, nums[i])) {
            map_remove(&window, nums[from]);
            sum -= nums[from++];
        }
        sum += nums[i];
        best = imax(best, sum);
    }
    map_free(&window);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(17, maximum_unique_subarray(INTS(4, 2, 4, 5, 6)));
    CHECK_INT(8, maximum_unique_subarray(INTS(5, 2, 1, 2, 5, 2, 1, 2, 5)));
    CHECK_INT(7, maximum_unique_subarray(INTS(7, 7)));
}
