//// h
/* Writes for each index the absolute difference of the sums on its left and on its right to out. */
void left_right_difference(const int *nums, int n, int *out);
//// v1
void left_right_difference(const int *nums, int n, int *out) {
    int *left = xcalloc((size_t)n, sizeof *left), *right = xcalloc((size_t)n, sizeof *right);
    for (int i = 1; i < n; i++) left[i] = left[i - 1] + nums[i - 1];
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] + nums[i + 1];
    for (int i = 0; i < n; i++) out[i] = abs(left[i] - right[i]);
    free(left);
    free(right);
}
//// v2
void left_right_difference(const int *nums, int n, int *out) {
    int left = 0, right = 0;
    for (int i = 0; i < n; i++) right += nums[i];
    for (int i = 0; i < n; i++) {
        right -= nums[i];
        out[i] = abs(left - right);
        left += nums[i];
    }
}
//// test
TEST(examples) {
    int out[4];
    left_right_difference(INTS(10, 4, 8, 3), out);
    CHECK_ARR(out, 4, 15, 1, 11, 22);
    left_right_difference(INTS(1), out);
    CHECK_ARR(out, 1, 0);
}
