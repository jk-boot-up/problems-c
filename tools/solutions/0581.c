//// h
/* Returns the length of the shortest contiguous part that must be sorted so that the whole array is sorted. */
int find_unsorted_subarray(const int *nums, int n);
//// v1
int find_unsorted_subarray(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), lo = 0, hi = n - 1;
    sort_ints(sorted, n);
    while (lo <= hi && nums[lo] == sorted[lo]) lo++;
    while (hi >= lo && nums[hi] == sorted[hi]) hi--;
    free(sorted);
    return hi - lo + 1;
}
//// v2
int find_unsorted_subarray(const int *nums, int n) {
    int start = 0, end = -1, max = INT_MIN, min = INT_MAX;
    for (int i = 0; i < n; i++) {
        max = imax(max, nums[i]);
        if (nums[i] < max) end = i; /* a larger number stands in front */
    }
    for (int i = n - 1; i >= 0; i--) {
        min = imin(min, nums[i]);
        if (nums[i] > min) start = i; /* a smaller number stands behind */
    }
    return end - start + 1;
}
//// test
TEST(examples) {
    CHECK_INT(5, find_unsorted_subarray(INTS(2, 6, 4, 8, 10, 9, 15)));
    CHECK_INT(0, find_unsorted_subarray(INTS(1, 2, 3, 4)));
    CHECK_INT(0, find_unsorted_subarray(INTS(1)));
    CHECK_INT(4, find_unsorted_subarray(INTS(1, 3, 2, 2, 2)));
    CHECK_INT(2, find_unsorted_subarray(INTS(2, 1)));
    CHECK_INT(0, find_unsorted_subarray(INTS(2, 2, 2)));
}
