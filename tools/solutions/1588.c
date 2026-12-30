//// h
/* Returns the sum of all contiguous parts with an odd length. */
int sum_odd_length_subarrays(const int *arr, int n);
//// v1
int sum_odd_length_subarrays(const int *arr, int n) {
    int *prefix = xmalloc((size_t)(n + 1) * sizeof *prefix), sum = 0;
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];
    for (int i = 0; i < n; i++) {
        for (int length = 1; i + length <= n; length += 2) sum += prefix[i + length] - prefix[i];
    }
    free(prefix);
    return sum;
}
//// v2
int sum_odd_length_subarrays(const int *arr, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        int parts = (i + 1) * (n - i); /* all parts that contain arr[i] */
        sum += arr[i] * ((parts + 1) / 2);
    }
    return sum;
}
//// test
TEST(examples) {
    CHECK_INT(58, sum_odd_length_subarrays(INTS(1, 4, 2, 5, 3)));
    CHECK_INT(3, sum_odd_length_subarrays(INTS(1, 2)));
    CHECK_INT(66, sum_odd_length_subarrays(INTS(10, 11, 12)));
    CHECK_INT(7, sum_odd_length_subarrays(INTS(7)));
}
