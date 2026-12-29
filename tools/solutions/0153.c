//// h
/* nums holds distinct values, sorted and then rotated. Returns the smallest one. */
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
        if (nums[mid] > nums[hi]) lo = mid + 1; else hi = mid;
    }
    return nums[lo];
}
//// test
TEST(rotated) {
    CHECK_INT(1, find_min(INTS(3, 4, 5, 1, 2)));
    CHECK_INT(0, find_min(INTS(4, 5, 6, 7, 0, 1, 2)));
}

TEST(not_rotated) {
    CHECK_INT(11, find_min(INTS(11, 13, 15, 17)));
}

TEST(single) {
    CHECK_INT(5, find_min(INTS(5)));
}
