//// h
/* Returns the index of target in the sorted nums, or -1. */
int search(const int *nums, int n, int target);
//// v1
int search(const int *nums, int n, int target) {
    for (int i = 0; i < n && nums[i] <= target; i++) {
        if (nums[i] == target) return i;
    }
    return -1;
}
//// v2
int search(const int *nums, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
//// test
TEST(searches) {
    int nums[] = {-1, 0, 3, 5, 9, 12};
    CHECK_INT(4, search(nums, 6, 9));
    CHECK_INT(-1, search(nums, 6, 2));
    CHECK_INT(0, search(nums, 6, -1));
    CHECK_INT(5, search(nums, 6, 12));
    CHECK_INT(-1, search(nums, 6, 13));
}
