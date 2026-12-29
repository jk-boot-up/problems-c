//// h
/* Returns the sum of the smallest numbers of all contiguous parts, modulo 1,000,000,007. All numbers are positive. */
int sum_subarray_mins(const int *arr, int n);
//// v1
int sum_subarray_mins(const int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int min = arr[i];
        for (int j = i; j < n; j++) {
            min = imin(min, arr[j]);
            sum += min;
        }
    }
    return (int)(sum % 1000000007);
}
//// v2
int sum_subarray_mins(const int *arr, int n) {
    Vec stack = {0};
    long long sum = 0;
    for (int r = 0; r <= n; r++) {
        while (stack.len > 0 && (r == n || arr[vec_top(&stack)] >= arr[r])) {
            int i = vec_pop(&stack), l = stack.len > 0 ? vec_top(&stack) : -1;
            sum += (long long)arr[i] * (i - l) * (r - i);
        }
        vec_push(&stack, r);
    }
    vec_free(&stack);
    return (int)(sum % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(17, sum_subarray_mins(INTS(3, 1, 2, 4)));
    CHECK_INT(444, sum_subarray_mins(INTS(11, 81, 94, 43, 3)));
    CHECK_INT(12, sum_subarray_mins(INTS(2, 2, 2)));
    CHECK_INT(5, sum_subarray_mins(INTS(5)));
}
