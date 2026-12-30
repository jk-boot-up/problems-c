//// h
/* Returns the number of contiguous parts whose sum times length is less than k. All numbers are positive. */
long long count_subarrays(const int *nums, int n, long long k);
//// v1
long long count_subarrays(const int *nums, int n, long long k) {
    long long *prefix = xcalloc((size_t)n + 1, sizeof *prefix), total = 0;
    for (int end = 1; end <= n; end++) {
        prefix[end] = prefix[end - 1] + nums[end - 1];
        int lo = 0, hi = end; /* search the first start with a small enough score */
        while (lo < hi) {
            int start = lo + (hi - lo) / 2;
            if ((prefix[end] - prefix[start]) * (end - start) < k) hi = start; else lo = start + 1;
        }
        total += end - lo;
    }
    free(prefix);
    return total;
}
//// v2
long long count_subarrays(const int *nums, int n, long long k) {
    long long sum = 0, total = 0;
    for (int left = 0, right = 0; right < n; right++) {
        sum += nums[right];
        while (sum * (right - left + 1) >= k) sum -= nums[left++];
        total += right - left + 1;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(6, count_subarrays(INTS(2, 1, 4, 3, 5), 10));
    CHECK_INT(5, count_subarrays(INTS(1, 1, 1), 5));
    CHECK_INT(0, count_subarrays(INTS(3, 4), 1));
}
