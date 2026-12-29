//// h
/* nums is sorted. Writes the squares of its numbers to out in ascending order. */
void sorted_squares(const int *nums, int n, int *out);
//// v1
void sorted_squares(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) out[i] = nums[i] * nums[i];
    sort_ints(out, n);
}
//// v2
void sorted_squares(const int *nums, int n, int *out) {
    for (int l = 0, r = n - 1, k = n - 1; k >= 0; k--) {
        int x = abs(nums[l]) > abs(nums[r]) ? nums[l++] : nums[r--]; /* the largest square is at one of the ends */
        out[k] = x * x;
    }
}
//// test
TEST(examples) {
    int out[5];
    sorted_squares(INTS(-4, -1, 0, 3, 10), out);
    CHECK_ARR(out, 5, 0, 1, 9, 16, 100);
    sorted_squares(INTS(-7, -3, 2, 3, 11), out);
    CHECK_ARR(out, 5, 4, 9, 9, 49, 121);
}
