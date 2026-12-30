//// h
/*
 * Every 0 in both arrays must be replaced by a positive number so that the sums are equal. Returns the smallest possible sum,
 * or -1.
 */
long long min_sum(const int *nums1, int m, const int *nums2, int n);
//// v1
/* Returns a copy with 1 instead of 0 and adds its numbers to sum. The caller frees it. */
static long long *fill(const int *nums, int n, long long *sum) {
    long long *filled = xmalloc((size_t)n * sizeof *filled);
    for (int i = 0; i < n; i++) *sum += filled[i] = nums[i] == 0 ? 1 : nums[i];
    return filled;
}

long long min_sum(const int *nums1, int m, const int *nums2, int n) {
    long long sum1 = 0, sum2 = 0, result = 0, *a = fill(nums1, m, &sum1), *b = fill(nums2, n, &sum2);
    bool first = sum1 < sum2;
    const int *nums = first ? nums1 : nums2;
    long long *smaller = first ? a : b, missing = llabs(sum1 - sum2);
    int size = first ? m : n, zero = size - 1;
    while (zero >= 0 && nums[zero] != 0) zero--;
    if (missing > 0 && zero < 0) {
        result = -1;
    } else {
        if (missing > 0) smaller[zero] += missing;
        for (int i = 0; i < size; i++) result += smaller[i];
    }
    free(a);
    free(b);
    return result;
}
//// v2
/* Returns the smallest possible sum and stores whether there is a 0. */
static long long smallest(const int *nums, int n, bool *has_zero) {
    long long sum = 0;
    *has_zero = false;
    for (int i = 0; i < n; i++) {
        sum += imax(nums[i], 1);
        if (nums[i] == 0) *has_zero = true;
    }
    return sum;
}

long long min_sum(const int *nums1, int m, const int *nums2, int n) {
    bool zero1, zero2;
    long long a = smallest(nums1, m, &zero1), b = smallest(nums2, n, &zero2);
    if ((a < b && !zero1) || (b < a && !zero2)) return -1;
    return lmax(a, b);
}
//// test
TEST(examples) {
    CHECK_INT(12, min_sum(INTS(3, 2, 0, 1, 0), INTS(6, 5, 0)));
    CHECK_INT(-1, min_sum(INTS(2, 0, 2, 0), INTS(1, 4)));
    CHECK_INT(5, min_sum(INTS(1, 4), INTS(5)));
    CHECK_INT(8, min_sum(INTS(0, 1), INTS(8)));
}
