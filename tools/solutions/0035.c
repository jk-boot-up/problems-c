//// h
/* Returns the index of target in the sorted nums, or the index where it belongs. */
int search_insert(const int *nums, int n, int target);
//// v1
int search_insert(const int *nums, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (nums[i] >= target) return i;
    }
    return n;
}
//// v2
int search_insert(const int *nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1; else hi = mid;
    }
    return lo;
}
//// test
TEST(finds) {
    int nums[] = {1, 3, 5, 6};
    CHECK_INT(2, search_insert(nums, 4, 5));
    CHECK_INT(1, search_insert(nums, 4, 2));
    CHECK_INT(4, search_insert(nums, 4, 7));
    CHECK_INT(0, search_insert(nums, 4, 0));
    CHECK_INT(0, search_insert(nums, 4, 1));
    CHECK_INT(3, search_insert(nums, 4, 6));
}
