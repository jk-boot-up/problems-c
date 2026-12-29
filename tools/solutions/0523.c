//// h
/* Returns whether a contiguous part with at least two of the numbers >= 0 has a sum that is a multiple of k. */
bool check_subarray_sum(const int *nums, int n, int k);
//// v1
bool check_subarray_sum(const int *nums, int n, int k) {
    for (int start = 0; start < n; start++) {
        long long rest = nums[start] % k;
        for (int end = start + 1; end < n; end++) {
            rest = (rest + nums[end]) % k;
            if (rest == 0) return true;
        }
    }
    return false;
}
//// v2
bool check_subarray_sum(const int *nums, int n, int k) {
    HashMap first = {0}; /* remainder of a prefix sum -> index where it occurred first */
    map_put(&first, 0, -1);
    long long rest = 0;
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        rest = (rest + nums[i]) % k;
        const long long *before = map_find(&first, rest);
        if (before) found = i - *before >= 2;
        else map_put(&first, rest, i);
    }
    map_free(&first);
    return found;
}
//// test
TEST(examples) {
    CHECK(check_subarray_sum(INTS(23, 2, 4, 6, 7), 6));
    CHECK(check_subarray_sum(INTS(23, 2, 6, 4, 7), 6));
    CHECK(!check_subarray_sum(INTS(23, 2, 6, 4, 7), 13));
}

TEST(edge_cases) {
    CHECK(!check_subarray_sum(INTS(0), 1));
    CHECK(check_subarray_sum(INTS(0, 0), 1));
    CHECK(check_subarray_sum(INTS(5, 0, 0, 0), 3));
    CHECK(!check_subarray_sum(INTS(1, 0), 2));
    CHECK(!check_subarray_sum(INTS(1000000000, 1000000000, 1000000000), INT_MAX));
}
