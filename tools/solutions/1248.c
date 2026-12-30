//// h
/* Returns the number of contiguous parts with exactly k odd numbers (k >= 1). */
int number_of_subarrays(const int *nums, int n, int k);
//// v1
int number_of_subarrays(const int *nums, int n, int k) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int odd = 0;
        for (int j = i; j < n && odd <= k; j++) {
            odd += nums[j] % 2;
            total += odd == k;
        }
    }
    return total;
}
//// v2
int number_of_subarrays(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), odd = 0, total = 0; /* beginnings per count of odd numbers */
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        odd += nums[i] % 2;
        if (odd >= k) total += seen[odd - k];
        seen[odd]++;
    }
    free(seen);
    return total;
}
//// v3
int number_of_subarrays(const int *nums, int n, int k) {
    int left = 0, odd = 0, starts = 0, total = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] % 2 == 1) {
            odd++;
            starts = 0;
        }
        for (; odd == k; starts++) odd -= nums[left++] % 2;
        total += starts;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(2, number_of_subarrays(INTS(1, 1, 2, 1, 1), 3));
    CHECK_INT(0, number_of_subarrays(INTS(2, 4, 6), 1));
    CHECK_INT(16, number_of_subarrays(INTS(2, 2, 2, 1, 2, 2, 1, 2, 2, 2), 2));
    CHECK_INT(3, number_of_subarrays(INTS(1, 3, 5), 1));
}
