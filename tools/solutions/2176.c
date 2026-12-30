//// h
/* Returns the number of pairs i < j with nums[i] == nums[j] for which i * j is divisible by k. */
int count_pairs(const int *nums, int n, int k);
//// v1
int count_pairs(const int *nums, int n, int k) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] == nums[j] && i * j % k == 0;
    }
    return pairs;
}
//// v2
static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

int count_pairs(const int *nums, int n, int k) {
    HashMap row = {0};                                         /* value -> its row in count */
    int (*count)[k + 1] = xcalloc((size_t)n, sizeof *count), pairs = 0; /* earlier indices i by gcd(i, k) */
    for (int j = 0; j < n; j++) {
        if (!map_has(&row, nums[j])) map_put(&row, nums[j], row.size);
        int *same = count[map_get(&row, nums[j], 0)], g = gcd(j, k);
        for (int d = 1; d <= k; d++) {
            if (d * g % k == 0) pairs += same[d];
        }
        same[g]++;
    }
    map_free(&row);
    free(count);
    return pairs;
}
//// sub
* Space: **O(v · k)** — the counters for `v` different values. => * Space: **O(n · k)** — a row of counters for each different value, at most `n`.
//// test
TEST(examples) {
    CHECK_INT(4, count_pairs(INTS(3, 1, 2, 2, 2, 1, 3), 2));
    CHECK_INT(0, count_pairs(INTS(1, 2, 3, 4), 1));
    CHECK_INT(6, count_pairs(INTS(5, 5, 5, 5), 1));
    CHECK_INT(15, count_pairs(INTS(7, 7, 7, 7, 7, 7, 7, 7), 6));
}
