//// h
/* Returns the length of the shortest contiguous part with a sum of at least k (k >= 1), or -1. */
int shortest_subarray(const int *nums, int n, int k);
//// v1
int shortest_subarray(const int *nums, int n, int k) {
    int best = n + 1;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum < k) continue;
            best = imin(best, j - i + 1);
            break;
        }
    }
    return best > n ? -1 : best;
}
//// v2
int shortest_subarray(const int *nums, int n, int k) {
    long long *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    int *starts = xmalloc(((size_t)n + 1) * sizeof *starts), head = 0, tail = 0, best = n + 1;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
    for (int j = 0; j <= n; j++) {
        while (head < tail && prefix[j] - prefix[starts[head]] >= k) best = imin(best, j - starts[head++]);
        while (head < tail && prefix[starts[tail - 1]] >= prefix[j]) tail--;
        starts[tail++] = j;
    }
    free(prefix);
    free(starts);
    return best > n ? -1 : best;
}
//// test
TEST(examples) {
    CHECK_INT(1, shortest_subarray(INTS(1), 1));
    CHECK_INT(-1, shortest_subarray(INTS(1, 2), 4));
    CHECK_INT(3, shortest_subarray(INTS(2, -1, 2), 3));
    CHECK_INT(2, shortest_subarray(INTS(84, -37, 32, 40, 95), 135));
    CHECK_INT(3, shortest_subarray(INTS(84, -37, 32, 40, 95), 167));
}
