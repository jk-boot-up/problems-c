//// h
/* Returns the number of contiguous parts whose largest number (all are >= 0) lies between left and right. */
int num_subarray_bounded_max(const int *nums, int n, int left, int right);
//// v1
int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int max = 0;
        for (int j = i; j < n; j++) {
            max = imax(max, nums[j]);
            if (max > right) break;
            total += max >= left;
        }
    }
    return total;
}
//// v2
/* Returns the number of contiguous parts without a number above the limit. */
static int at_most(const int *nums, int n, int limit) {
    int total = 0, run = 0;
    for (int i = 0; i < n; i++) {
        run = nums[i] <= limit ? run + 1 : 0;
        total += run;
    }
    return total;
}

int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    return at_most(nums, n, right) - at_most(nums, n, left - 1);
}
//// v3
int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    int total = 0, too_large = -1, enough = -1; /* last indices with a number above right, and of at least left */
    for (int i = 0; i < n; i++) {
        if (nums[i] > right) too_large = i;
        if (nums[i] >= left) enough = i;
        total += enough - too_large;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(3, num_subarray_bounded_max(INTS(2, 1, 4, 3), 2, 3));
    CHECK_INT(7, num_subarray_bounded_max(INTS(2, 9, 2, 5, 6), 2, 8));
    CHECK_INT(0, num_subarray_bounded_max(INTS(1, 1, 9), 2, 8));
}
