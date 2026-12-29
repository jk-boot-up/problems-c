//// h
/* nums was sorted and then rotated; numbers may occur several times. Returns whether target is one of them. */
bool search(const int *nums, int n, int target);
//// v1
bool search(const int *nums, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (nums[i] == target) return true;
    }
    return false;
}
//// v2
bool search(const int *nums, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return true;
        if (nums[lo] == nums[mid] && nums[mid] == nums[hi]) { /* both sides look the same */
            lo++;
            hi--;
        } else if (nums[lo] <= nums[mid]) { /* the left half is sorted */
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1; else lo = mid + 1;
        } else {
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1; else hi = mid - 1;
        }
    }
    return false;
}
//// test
TEST(examples) {
    CHECK(search(INTS(2, 5, 6, 0, 0, 1, 2), 0));
    CHECK(!search(INTS(2, 5, 6, 0, 0, 1, 2), 3));
    CHECK(search(INTS(1, 0, 1, 1, 1), 0));
    CHECK(!search(INTS(1), 0));
}
