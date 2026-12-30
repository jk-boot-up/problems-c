//// h
/* Returns the largest difference between neighbours in the sorted order of the numbers (>= 0), or 0 if n < 2. */
int maximum_gap(const int *nums, int n);
//// v1
int maximum_gap(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), gap = 0;
    sort_ints(sorted, n);
    for (int i = 1; i < n; i++) gap = imax(gap, sorted[i] - sorted[i - 1]);
    free(sorted);
    return gap;
}
//// v2
int maximum_gap(const int *nums, int n) {
    enum { SIZE = 1 << 16 };
    int *a = copy_ints(nums, n), *out = xmalloc((size_t)n * sizeof *out), gap = 0;
    for (int shift = 0; shift < 32; shift += 16) {
        int *start = xcalloc(SIZE + 1, sizeof *start); /* where the numbers with each digit begin */
        for (int i = 0; i < n; i++) start[(a[i] >> shift & 0xffff) + 1]++;
        for (int d = 1; d <= SIZE; d++) start[d] += start[d - 1];
        for (int i = 0; i < n; i++) out[start[a[i] >> shift & 0xffff]++] = a[i];
        free(start);
        int *t = a;
        a = out;
        out = t;
    }
    for (int i = 1; i < n; i++) gap = imax(gap, a[i] - a[i - 1]);
    free(a);
    free(out);
    return gap;
}
//// v3
int maximum_gap(const int *nums, int n) {
    int min = INT_MAX, max = 0;
    for (int i = 0; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    if (min == max) return 0;
    int width = imax(1, (max - min) / (n - 1)), buckets = (max - min) / width + 1;
    int *low = xmalloc((size_t)buckets * sizeof *low), *high = xcalloc((size_t)buckets, sizeof *high);
    for (int b = 0; b < buckets; b++) low[b] = -1; /* empty */
    for (int i = 0; i < n; i++) {
        int b = (nums[i] - min) / width;
        low[b] = low[b] < 0 ? nums[i] : imin(low[b], nums[i]);
        high[b] = imax(high[b], nums[i]);
    }
    int gap = 0, last = min;
    for (int b = 0; b < buckets; b++) {
        if (low[b] < 0) continue;
        gap = imax(gap, low[b] - last);
        last = high[b];
    }
    free(low);
    free(high);
    return gap;
}
//// test
TEST(examples) {
    CHECK_INT(3, maximum_gap(INTS(3, 6, 9, 1)));
    CHECK_INT(0, maximum_gap(INTS(10)));
    CHECK_INT(0, maximum_gap(INTS(5, 5, 5)));
    CHECK_INT(999999999, maximum_gap(INTS(1, 1000000000)));
    CHECK_INT(9, maximum_gap(INTS(15, 1, 24, 3, 6, 2)));
}
