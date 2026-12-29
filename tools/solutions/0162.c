//// h
/* Returns the index of a value larger than its neighbours; the places outside the array count as minus infinity. */
int find_peak_element(const int *nums, int n);
//// v1
int find_peak_element(const int *nums, int n) {
    for (int i = 0; i + 1 < n; i++) {
        if (nums[i] > nums[i + 1]) return i;
    }
    return n - 1;
}
//// v2
int find_peak_element(const int *nums, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < nums[mid + 1]) lo = mid + 1; else hi = mid;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_peak_element(INTS(1, 2, 3, 1)));
    int i = find_peak_element(INTS(1, 2, 1, 3, 5, 6, 4));
    CHECK(i == 1 || i == 5);
}

TEST(edges) {
    CHECK_INT(0, find_peak_element(INTS(1)));
    CHECK_INT(0, find_peak_element(INTS(3, 2, 1)));
    CHECK_INT(2, find_peak_element(INTS(1, 2, 3)));
}
