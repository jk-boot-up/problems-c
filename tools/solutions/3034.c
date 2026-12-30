//// h
/*
 * The pattern consists of 1 (the next number is larger), 0 (equal) and -1 (smaller). Returns how many contiguous parts of
 * m + 1 numbers match it.
 */
int count_matching_subarrays(const int *nums, int n, const int *pattern, int m);
//// v1
int count_matching_subarrays(const int *nums, int n, const int *pattern, int m) {
    int count = 0;
    for (int i = 0; i + m < n; i++) {
        int k = 0;
        while (k < m && cmp_int(&nums[i + k + 1], &nums[i + k]) == pattern[k]) k++;
        count += k == m;
    }
    return count;
}
//// v2
int count_matching_subarrays(const int *nums, int n, const int *pattern, int m) {
    int *border = xcalloc((size_t)m, sizeof *border), count = 0; /* longest start that is also an end, up to each index */
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && pattern[i] != pattern[k]) k = border[k - 1];
        if (pattern[i] == pattern[k]) k++;
        border[i] = k;
    }
    for (int i = 1, k = 0; i < n; i++) { /* k: matched part of the pattern */
        int sign = cmp_int(&nums[i], &nums[i - 1]);
        while (k > 0 && (k == m || sign != pattern[k])) k = border[k - 1];
        if (sign == pattern[k]) k++;
        count += k == m;
    }
    free(border);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(4, count_matching_subarrays(INTS(1, 2, 3, 4, 5, 6), INTS(1, 1)));
    CHECK_INT(2, count_matching_subarrays(INTS(1, 4, 4, 1, 3, 5, 5, 3), INTS(1, 0, -1)));
    CHECK_INT(2, count_matching_subarrays(INTS(3, 3, 2, 2), INTS(0)));
}
