//// h
/* Returns the largest nums[j] - nums[i] with i < j and nums[i] < nums[j], or -1. */
int maximum_difference(const int *nums, int n);
//// v1
int maximum_difference(const int *nums, int n) {
    int best = -1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[j] > nums[i]) best = imax(best, nums[j] - nums[i]);
        }
    }
    return best;
}
//// v2
int maximum_difference(const int *nums, int n) {
    int min = nums[0], best = -1;
    for (int i = 1; i < n; i++) {
        if (nums[i] > min) best = imax(best, nums[i] - min);
        else min = nums[i];
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, maximum_difference(INTS(7, 1, 5, 4)));
    CHECK_INT(-1, maximum_difference(INTS(9, 4, 3, 2)));
    CHECK_INT(9, maximum_difference(INTS(1, 5, 2, 10)));
    CHECK_INT(-1, maximum_difference(INTS(3, 3)));
}
