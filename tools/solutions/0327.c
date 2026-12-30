//// h
/* Returns the number of contiguous parts whose sum is from lower to upper. */
int count_range_sum(const int *nums, int n, int lower, int upper);
//// v1
int count_range_sum(const int *nums, int n, int lower, int upper) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            count += lower <= sum && sum <= upper;
        }
    }
    return count;
}
//// v2
/* Sorts p[from] to p[to - 1] and returns the number of pairs in it whose difference is in the range. */
static int sort(long long *p, long long *buffer, int from, int to, int lower, int upper) {
    if (to - from < 2) return 0;
    int mid = from + (to - from) / 2;
    int count = sort(p, buffer, from, mid, lower, upper) + sort(p, buffer, mid, to, lower, upper);
    for (int i = from, lo = mid, hi = mid; i < mid; i++) {
        while (lo < to && p[lo] - p[i] < lower) lo++;
        while (hi < to && p[hi] - p[i] <= upper) hi++;
        count += hi - lo;
    }
    for (int i = from, l = from, r = mid; i < to; i++) {
        buffer[i] = r == to || (l < mid && p[l] <= p[r]) ? p[l++] : p[r++];
    }
    memcpy(p + from, buffer + from, (size_t)(to - from) * sizeof *p);
    return count;
}

int count_range_sum(const int *nums, int n, int lower, int upper) {
    size_t size = (size_t)n + 1;
    long long *prefix = xmalloc(size * sizeof *prefix), *buffer = xmalloc(size * sizeof *buffer);
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
    int count = sort(prefix, buffer, 0, n + 1, lower, upper);
    free(prefix);
    free(buffer);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(3, count_range_sum(INTS(-2, 5, -1), -2, 2));
    CHECK_INT(1, count_range_sum(INTS(0), 0, 0));
    CHECK_INT(0, count_range_sum(INTS(2147483647, 2147483647), -5, 5));
    CHECK_INT(6, count_range_sum(INTS(0, 0, 0), 0, 0));
}
