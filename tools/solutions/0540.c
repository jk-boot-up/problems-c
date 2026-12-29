//// h
/* The array is sorted; every number occurs twice, but one occurs only once. Returns this one. */
int single_non_duplicate(const int *nums, int n);
//// v1
int single_non_duplicate(const int *nums, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    return x;
}
//// v2
int single_non_duplicate(const int *nums, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;
        if (nums[mid] == nums[mid + 1]) lo = mid + 2; else hi = mid;
    }
    return nums[lo];
}
//// test
TEST(examples) {
    CHECK_INT(2, single_non_duplicate(INTS(1, 1, 2, 3, 3, 4, 4, 8, 8)));
    CHECK_INT(10, single_non_duplicate(INTS(3, 3, 7, 7, 10, 11, 11)));
    CHECK_INT(5, single_non_duplicate(INTS(5)));
    CHECK_INT(1, single_non_duplicate(INTS(1, 2, 2, 3, 3)));
    CHECK_INT(9, single_non_duplicate(INTS(2, 2, 3, 3, 9)));
}
