//// h
/* nums was sorted and then rotated; numbers may occur several times. Returns the smallest one. */
int find_min(const int *nums, int n);
//// v1
int find_min(const int *nums, int n) {
    for (int i = 1; i < n; i++) {
        if (nums[i] < nums[i - 1]) return nums[i];
    }
    return nums[0];
}
//// v2
int find_min(const int *nums, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else if (nums[mid] < nums[hi]) hi = mid;
        else hi--; /* nums[mid] is the same number */
    }
    return nums[lo];
}
//// test
TEST(examples) {
    CHECK_INT(1, find_min(INTS(1, 3, 5)));
    CHECK_INT(0, find_min(INTS(2, 2, 2, 0, 1)));
    CHECK_INT(1, find_min(INTS(3, 1, 3)));
    CHECK_INT(1, find_min(INTS(1, 1, 1, 1)));
}
