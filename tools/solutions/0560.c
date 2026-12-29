//// h
/* Returns the number of non-empty subarrays whose sum is k. */
int subarray_sum(const int *nums, int n, int k);
//// v1
int subarray_sum(const int *nums, int n, int k) {
    int count = 0;
    for (int start = 0; start < n; start++) {
        int sum = 0;
        for (int end = start; end < n; end++) {
            sum += nums[end];
            if (sum == k) count++;
        }
    }
    return count;
}
//// v2
int subarray_sum(const int *nums, int n, int k) {
    HashMap seen = {0}; /* prefix sum -> how often it occurred */
    map_put(&seen, 0, 1);
    int sum = 0, count = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        count += (int)map_get(&seen, sum - k, 0);
        ++*map_at(&seen, sum);
    }
    map_free(&seen);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, subarray_sum(INTS(1, 1, 1), 2));
    CHECK_INT(2, subarray_sum(INTS(1, 2, 3), 3));
}

TEST(negatives) {
    CHECK_INT(4, subarray_sum(INTS(1, -1, 1, -1), 0));
}
