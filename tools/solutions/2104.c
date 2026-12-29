//// h
/* Returns the sum of the largest minus the smallest number over all contiguous parts. */
long long sub_array_ranges(const int *nums, int n);
//// v1
long long sub_array_ranges(const int *nums, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int min = nums[i], max = nums[i];
        for (int j = i + 1; j < n; j++) {
            min = imin(min, nums[j]);
            max = imax(max, nums[j]);
            sum += (long long)max - min;
        }
    }
    return sum;
}
//// v2
/* Returns the sum of the largest sign * nums[i] over all contiguous parts. */
static long long sum_of_maxima(const int *nums, int n, long long sign) {
    long long sum = 0;
    Vec stack = {0};
    for (int r = 0; r <= n; r++) {
        while (stack.len > 0 && (r == n || sign * nums[r] > sign * nums[vec_top(&stack)])) {
            int i = vec_pop(&stack), l = stack.len == 0 ? -1 : vec_top(&stack);
            sum += sign * nums[i] * (i - l) * (r - i); /* the parts in which nums[i] is the largest */
        }
        vec_push(&stack, r);
    }
    vec_free(&stack);
    return sum;
}

long long sub_array_ranges(const int *nums, int n) { return sum_of_maxima(nums, n, 1) + sum_of_maxima(nums, n, -1); }
//// test
TEST(examples) {
    CHECK_INT(4, sub_array_ranges(INTS(1, 2, 3)));
    CHECK_INT(4, sub_array_ranges(INTS(1, 3, 3)));
    CHECK_INT(59, sub_array_ranges(INTS(4, -2, -3, 4, 1)));
    CHECK_INT(0, sub_array_ranges(INTS(7)));
}
