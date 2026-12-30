//// h
/* Moves every 0 to the end of nums and keeps the order of the other values. */
void move_zeroes(int *nums, int n);
//// v1
void move_zeroes(int *nums, int n) {
    int *result = xcalloc((size_t)n, sizeof *result);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] != 0) result[k++] = nums[i];
    }
    memcpy(nums, result, (size_t)n * sizeof *nums);
    free(result);
}
//// v2
void move_zeroes(int *nums, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] != 0) swap_int(&nums[k++], &nums[i]);
    }
}
//// test
TEST(example) {
    int a[] = {0, 1, 0, 3, 12};
    move_zeroes(a, 5);
    CHECK_ARR(a, 5, 1, 3, 12, 0, 0);
}

TEST(no_zeros) {
    int a[] = {1, 2};
    move_zeroes(a, 2);
    CHECK_ARR(a, 2, 1, 2);
}
