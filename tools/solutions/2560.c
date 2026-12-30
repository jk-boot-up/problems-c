//// h
/*
 * A robber takes the money of at least k houses, no two of them neighbours. Returns the smallest possible value of the
 * largest amount taken from one house. It is always possible to rob k houses.
 */
int min_capability(const int *nums, int n, int k);
//// v1
int min_capability(const int *nums, int n, int k) {
    size_t size = ((size_t)k + 1) * sizeof(int);
    int *before = xmalloc(size), *last = xmalloc(size), *now = xmalloc(size); /* capability for j houses */
    for (int j = 0; j <= k; j++) before[j] = last[j] = now[j] = j == 0 ? 0 : INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= k; j++) now[j] = imin(last[j], imax(nums[i], before[j - 1]));
        int *t = before;
        before = last;
        last = now;
        now = t;
    }
    int result = last[k];
    free(before);
    free(last);
    free(now);
    return result;
}
//// v2
int min_capability(const int *nums, int n, int k) {
    int lo = 1, hi = 0;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2, houses = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] > mid) continue;
            houses++;
            i++; /* skip the neighbour */
        }
        if (houses >= k) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(5, min_capability(INTS(2, 3, 5, 9), 2));
    CHECK_INT(2, min_capability(INTS(2, 7, 9, 3, 1), 2));
    CHECK_INT(9, min_capability(INTS(9, 9, 9), 1));
    CHECK_INT(4, min_capability(INTS(4, 1, 3, 1, 2), 3));
}
