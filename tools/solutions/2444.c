//// h
/* Returns the number of contiguous parts whose smallest number is min_k and whose largest is max_k. */
long long count_subarrays(const int *nums, int n, int min_k, int max_k);
//// v1
long long count_subarrays(const int *nums, int n, int min_k, int max_k) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int min = nums[i], max = nums[i];
        for (int j = i; j < n; j++) {
            min = imin(min, nums[j]);
            max = imax(max, nums[j]);
            if (min < min_k || max > max_k) break;
            total += min == min_k && max == max_k;
        }
    }
    return total;
}
//// v2
long long count_subarrays(const int *nums, int n, int min_k, int max_k) {
    long long total = 0;
    int last_min = -1, last_max = -1, last_bad = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] == min_k) last_min = i;
        if (nums[i] == max_k) last_max = i;
        if (nums[i] < min_k || nums[i] > max_k) last_bad = i;
        total += imax(0, imin(last_min, last_max) - last_bad);
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(2, count_subarrays(INTS(1, 3, 5, 2, 7, 5), 1, 5));
    CHECK_INT(10, count_subarrays(INTS(1, 1, 1, 1), 1, 1));
    CHECK_INT(0, count_subarrays(INTS(4, 3), 3, 5));
    CHECK_INT(4, count_subarrays(INTS(2, 1, 5, 3), 1, 5));
}
