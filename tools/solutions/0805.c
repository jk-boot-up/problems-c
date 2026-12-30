//// h
/*
 * Returns whether the n <= 30 numbers (>= 0) can be divided into two parts, both not empty, with the same average.
 */
bool split_array_same_average(const int *nums, int n);
//// v1
/* Returns the sums of all 2^n subsets; bit i of the index stands for element i. The caller frees them. */
static int *sums(const int *a, int n) {
    int *sum = xcalloc((size_t)1 << n, sizeof *sum);
    for (int m = 1; m < 1 << n; m++) sum[m] = sum[m & (m - 1)] + a[__builtin_ctz((unsigned)m)];
    return sum;
}

bool split_array_same_average(const int *nums, int n) {
    if (n == 1) return false;
    int *a = xmalloc((size_t)n * sizeof *a), total = 0, half = n / 2;
    for (int i = 0; i < n; i++) total += nums[i];
    for (int i = 0; i < n; i++) a[i] = n * nums[i] - total;
    int *left = sums(a, half), *right = sums(a + half, n - half), all = left[(1 << half) - 1];
    int full = (1 << (n - half)) - 1; /* index of the whole right half */
    HashMap some = {0};               /* sums of the left half, but not of nothing or everything */
    for (int m = 1; m < (1 << half) - 1; m++) map_add(&some, left[m]);
    bool found = all == 0 || map_has(&some, 0);
    for (int m = 1; m <= full && !found; m++) {
        found = right[m] == 0 || map_has(&some, -right[m]) || (right[m] == -all && m < full);
    }
    map_free(&some);
    free(a);
    free(left);
    free(right);
    return found;
}
//// v2
bool split_array_same_average(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    unsigned *sizes = xcalloc((size_t)total + 1, sizeof *sizes); /* bit k: k elements can have this sum */
    sizes[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int s = total; s >= nums[i]; s--) sizes[s] |= sizes[s - nums[i]] << 1;
    }
    bool found = false;
    for (int k = 1; k < n && !found; k++) found = total * k % n == 0 && (sizes[total * k / n] >> k & 1) == 1;
    free(sizes);
    return found;
}
//// test
TEST(examples) {
    CHECK(split_array_same_average(INTS(1, 2, 3, 4, 5, 6, 7, 8)));
    CHECK(!split_array_same_average(INTS(3, 1)));
    CHECK(!split_array_same_average(INTS(5)));
    CHECK(split_array_same_average(INTS(5, 3, 11, 19, 2)));
    CHECK(!split_array_same_average(INTS(0, 0, 1)));
    CHECK(split_array_same_average(INTS(0, 0)));
}
