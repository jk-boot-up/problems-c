//// h
/*
 * Welds some of the n rods together to two supports of the same height. Returns the largest possible height, or 0.
 */
int tallest_billboard(const int *rods, int n);
//// v1
/* Uses the next of n rods; rest is their total length. */
static void place(const int *rods, int n, int left, int right, int rest, int *best) {
    if (left == right) *best = imax(*best, left);
    if (n == 0 || left + right + rest <= 2 * *best) return;
    rest -= rods[0];
    place(rods + 1, n - 1, left + rods[0], right, rest, best);
    place(rods + 1, n - 1, left, right + rods[0], rest, best);
    place(rods + 1, n - 1, left, right, rest, best);
}

int tallest_billboard(const int *rods, int n) {
    int total = 0, best = 0;
    for (int i = 0; i < n; i++) total += rods[i];
    place(rods, n, 0, 0, total, &best);
    return best;
}
//// v2
int tallest_billboard(const int *rods, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += rods[i];
    size_t size = ((size_t)total + 1) * sizeof(int);
    int *low = xmalloc(size), *before = xmalloc(size); /* tallest lower support for each difference, or -1 */
    for (int d = 0; d <= total; d++) low[d] = d == 0 ? 0 : -1;
    for (int i = 0; i < n; i++) {
        int rod = rods[i];
        memcpy(before, low, size);
        for (int d = 0; d + rod <= total; d++) {
            if (before[d] < 0) continue;
            low[d + rod] = imax(low[d + rod], before[d]);
            int e = abs(d - rod);
            low[e] = imax(low[e], before[d] + imin(d, rod));
        }
    }
    int result = low[0];
    free(low);
    free(before);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, tallest_billboard(INTS(1, 2, 3, 6)));
    CHECK_INT(10, tallest_billboard(INTS(1, 2, 3, 4, 5, 6)));
    CHECK_INT(0, tallest_billboard(INTS(1, 2)));
}
