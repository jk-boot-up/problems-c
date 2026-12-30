//// h
/*
 * The first jump is 1 long, and each next one at most 1 shorter or longer than the one before. Returns whether the frog can
 * get from the first to the last of the stones, whose positions ascend from 0.
 */
bool can_cross(const int *stones, int n);
//// v1
/* Continues from stone i after a jump of length k. */
static bool cross(const int *stones, int n, int i, int k) {
    if (i == n - 1) return true;
    for (int next = imax(1, k - 1); next <= k + 1; next++) {
        int target = stones[i] + next;
        const int *stone = bsearch(&target, stones + i + 1, (size_t)(n - i - 1), sizeof *stones, cmp_int);
        if (stone && cross(stones, n, (int)(stone - stones), next)) return true;
    }
    return false;
}

bool can_cross(const int *stones, int n) {
    return cross(stones, n, 0, 0);
}
//// v2
bool can_cross(const int *stones, int n) {
    HashMap index = {0};
    for (int i = 0; i < n; i++) map_put(&index, stones[i], i);
    bool (*lands)[n + 1] = xcalloc((size_t)n, sizeof *lands); /* lands[i][k]: a jump of length k can end on stone i */
    lands[0][0] = true;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k <= i; k++) {
            if (!lands[i][k]) continue;
            for (int next = imax(1, k - 1); next <= k + 1; next++) {
                const long long *j = map_find(&index, stones[i] + next);
                if (j) lands[*j][next] = true;
            }
        }
    }
    bool result = false;
    for (int k = 0; k <= n; k++) result |= lands[n - 1][k];
    map_free(&index);
    free(lands);
    return result;
}
//// test
TEST(examples) {
    CHECK(can_cross(INTS(0, 1, 3, 5, 6, 8, 12, 17)));
    CHECK(!can_cross(INTS(0, 1, 2, 3, 4, 8, 9, 11)));
    CHECK(!can_cross(INTS(0, 2)));
    CHECK(can_cross(INTS(0, 1)));
    CHECK(!can_cross(INTS(0, 1, 3, 6, 10, 13, 15, 18, 2000000000)));
}
