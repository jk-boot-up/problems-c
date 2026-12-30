//// h
/*
 * Each of the q queries {l, r, value} allows to lower every number with an index from l to r by at most the value. Returns
 * the smallest k for which the first k queries are enough to make all n numbers 0, or -1.
 */
int min_zero_array(const int *nums, int n, int (*queries)[3], int q);
//// v1
static bool enough(const int *nums, int n, int (*queries)[3], int k) {
    long long *change = xcalloc((size_t)n + 1, sizeof *change), active = 0;
    for (int i = 0; i < k; i++) {
        change[queries[i][0]] += queries[i][2];
        change[queries[i][1] + 1] -= queries[i][2];
    }
    bool possible = true;
    for (int i = 0; i < n && possible; i++) possible = (active += change[i]) >= nums[i];
    free(change);
    return possible;
}

int min_zero_array(const int *nums, int n, int (*queries)[3], int q) {
    int lo = 0, hi = q;
    if (!enough(nums, n, queries, hi)) return -1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (enough(nums, n, queries, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// v2
int min_zero_array(const int *nums, int n, int (*queries)[3], int q) {
    long long *change = xcalloc((size_t)n + 1, sizeof *change), active = 0;
    int used = 0;
    for (int i = 0; i < n && used >= 0; i++) {
        active += change[i];
        while (active < nums[i]) {
            if (used == q) {
                used = -1;
                break;
            }
            const int *query = queries[used++];
            if (query[1] < i) continue;
            if (query[0] <= i) active += query[2]; else change[query[0]] += query[2];
            change[query[1] + 1] -= query[2];
        }
    }
    free(change);
    return used;
}
//// test
TEST(examples) {
    CHECK_INT(2, min_zero_array(INTS(2, 0, 2), ROWS(3, {0, 2, 1}, {0, 2, 1}, {1, 1, 3})));
    CHECK_INT(-1, min_zero_array(INTS(4, 3, 2, 1), ROWS(3, {1, 3, 2}, {0, 2, 1})));
    CHECK_INT(0, min_zero_array(INTS(0, 0), ROWS(3, {0, 1, 1})));
    CHECK_INT(3, min_zero_array(INTS(0, 8), ROWS(3, {0, 1, 4}, {0, 0, 5}, {1, 1, 4})));
}
