//// h
/* Returns how many windows of k neighbouring numbers have an average of at least threshold. */
int num_of_subarrays(const int *arr, int n, int k, int threshold);
//// v1
int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int count = 0;
    for (int i = 0; i + k <= n; i++) {
        int sum = 0;
        for (int j = i; j < i + k; j++) sum += arr[j];
        count += sum >= k * threshold;
    }
    return count;
}
//// v2
int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), count = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];
    for (int i = k; i <= n; i++) count += prefix[i] - prefix[i - k] >= k * threshold;
    free(prefix);
    return count;
}
//// v3
int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int sum = -k * threshold, count = 0; /* sum of the window minus the needed sum */
    for (int i = 0; i < n; i++) {
        sum += arr[i];
        if (i >= k) sum -= arr[i - k];
        count += i >= k - 1 && sum >= 0;
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(3, num_of_subarrays(INTS(2, 2, 2, 2, 5, 5, 5, 8), 3, 4));
    CHECK_INT(6, num_of_subarrays(INTS(11, 13, 17, 23, 29, 31, 7, 5, 2, 3), 3, 5));
    CHECK_INT(1, num_of_subarrays(INTS(7), 1, 7));
}
