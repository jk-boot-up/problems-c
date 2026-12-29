//// h
/* Returns the first index with equal sums on its left and on its right, or -1. */
int pivot_index(const int *nums, int n);
//// v1
int pivot_index(const int *nums, int n) {
    for (int i = 0; i < n; i++) {
        int left = 0, right = 0;
        for (int j = 0; j < i; j++) left += nums[j];
        for (int j = i + 1; j < n; j++) right += nums[j];
        if (left == right) return i;
    }
    return -1;
}
//// v2
int pivot_index(const int *nums, int n) {
    int total = 0, left = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    for (int i = 0; i < n; i++) {
        if (left == total - left - nums[i]) return i;
        left += nums[i];
    }
    return -1;
}
//// test
TEST(examples) {
    CHECK_INT(3, pivot_index(INTS(1, 7, 3, 6, 5, 6)));
    CHECK_INT(-1, pivot_index(INTS(1, 2, 3)));
    CHECK_INT(0, pivot_index(INTS(2, 1, -1)));
}
