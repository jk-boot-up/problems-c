//// h
/* Returns the k-th smallest (from 1) of the distances |nums[i] - nums[j]| of all pairs. No number is negative. */
int smallest_distance_pair(const int *nums, int n, int k);
//// v1
int smallest_distance_pair(const int *nums, int n, int k) {
    int max = 0, distance = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count); /* number of pairs with each distance */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) count[abs(nums[i] - nums[j])]++;
    }
    while (k > count[distance]) k -= count[distance++];
    free(count);
    return distance;
}
//// v2
int smallest_distance_pair(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int lo = 0, hi = sorted[n - 1] - sorted[0];
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2, pairs = 0; /* pairs with at most this distance */
        for (int l = 0, r = 1; r < n; r++) {
            while (sorted[r] - sorted[l] > limit) l++;
            pairs += r - l;
        }
        if (pairs >= k) hi = limit; else lo = limit + 1;
    }
    free(sorted);
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(0, smallest_distance_pair(INTS(1, 3, 1), 1));
    CHECK_INT(0, smallest_distance_pair(INTS(1, 1, 1), 2));
    CHECK_INT(5, smallest_distance_pair(INTS(1, 6, 1), 3));
    CHECK_INT(3, smallest_distance_pair(INTS(9, 1, 4, 12, 6), 4));
}
