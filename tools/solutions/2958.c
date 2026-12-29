//// h
/* Returns the length of the longest contiguous part in which every number occurs at most k times. */
int max_subarray_length(const int *nums, int n, int k);
//// v1
int max_subarray_length(const int *nums, int n, int k) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        int j = i;
        while (j < n && ++*map_at(&count, nums[j]) <= k) j++;
        best = imax(best, j - i);
        map_free(&count);
    }
    return best;
}
//// v2
int max_subarray_length(const int *nums, int n, int k) {
    HashMap count = {0};
    int best = 0;
    for (int left = 0, right = 0; right < n; right++) {
        ++*map_at(&count, nums[right]);
        while (map_get(&count, nums[right], 0) > k) --*map_at(&count, nums[left++]);
        best = imax(best, right - left + 1);
    }
    map_free(&count);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, max_subarray_length(INTS(1, 2, 3, 1, 2, 3, 1, 2), 2));
    CHECK_INT(2, max_subarray_length(INTS(1, 2, 1, 2, 1, 2, 1, 2), 1));
    CHECK_INT(4, max_subarray_length(INTS(5, 5, 5, 5, 5, 5, 5), 4));
}
