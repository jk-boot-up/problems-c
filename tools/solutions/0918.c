//// h
/* Returns the largest sum of a non-empty subarray that may wrap around from the end to the start. */
int max_subarray_sum_circular(const int *nums, int n);
//// v1
int max_subarray_sum_circular(const int *nums, int n) {
    int best = nums[0];
    for (int start = 0; start < n; start++) {
        int sum = 0;
        for (int length = 0; length < n; length++) {
            sum += nums[(start + length) % n];
            best = imax(best, sum);
        }
    }
    return best;
}
//// v2
int max_subarray_sum_circular(const int *nums, int n) {
    int total = 0, cur_max = 0, cur_min = 0, best = nums[0], worst = nums[0];
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        cur_max = imax(x, cur_max + x);
        best = imax(best, cur_max);
        cur_min = imin(x, cur_min + x);
        worst = imin(worst, cur_min);
        total += x;
    }
    return best < 0 ? best : imax(best, total - worst);
}
//// test
TEST(finds) {
    CHECK_INT(3, max_subarray_sum_circular(INTS(1, -2, 3, -2)));
    CHECK_INT(10, max_subarray_sum_circular(INTS(5, -3, 5)));
    CHECK_INT(-2, max_subarray_sum_circular(INTS(-3, -2, -3)));
    CHECK_INT(4, max_subarray_sum_circular(INTS(3, -1, 2, -1)));
    CHECK_INT(-2, max_subarray_sum_circular(INTS(-2)));
}
