//// h
/* nums holds distinct values, sorted and then rotated. Returns the index of target, or -1. */
int search(const int *nums, int n, int target);
//// v1
int search(const int *nums, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo < hi) { /* find the smallest value */
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else hi = mid;
    }
    int start = lo;
    lo = 0;
    hi = n - 1;
    while (lo <= hi) { /* search as if the array were not rotated */
        int mid = lo + (hi - lo) / 2, index = (start + mid) % n;
        if (nums[index] == target) return index;
        if (nums[index] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}
//// v2
int search(const int *nums, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] <= nums[mid]) { /* the left half is sorted */
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1; else lo = mid + 1;
        } else {
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1; else hi = mid - 1;
        }
    }
    return -1;
}
//// test
TEST(searches) {
    int nums[] = {4, 5, 6, 7, 0, 1, 2};
    CHECK_INT(4, search(nums, 7, 0));
    CHECK_INT(-1, search(nums, 7, 3));
    CHECK_INT(0, search(nums, 7, 4));
    CHECK_INT(6, search(nums, 7, 2));
    CHECK_INT(3, search(nums, 7, 7));
}

TEST(single) {
    CHECK_INT(-1, search(INTS(1), 0));
    CHECK_INT(0, search(INTS(1), 1));
}
