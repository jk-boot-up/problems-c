//// h
/*
 * An envelope {width, height} fits into another one if both numbers are smaller. Returns how many can be put into each other
 * at most.
 */
int max_envelopes(int (*envelopes)[2], int n);
//// v1
int max_envelopes(int (*envelopes)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), *dp = xcalloc((size_t)n, sizeof *dp), best = 0;
    memcpy(e, envelopes, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_first);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (e[j][0] < e[i][0] && e[j][1] < e[i][1]) dp[i] = imax(dp[i], dp[j]);
        }
        best = imax(best, ++dp[i]);
    }
    free(e);
    free(dp);
    return best;
}
//// v2
/* Orders by rising width, then by falling height. */
static int cmp_envelope(const void *a, const void *b) {
    int width = cmp_int(a, b);
    return width != 0 ? width : cmp_int((const int *)b + 1, (const int *)a + 1);
}

int max_envelopes(int (*envelopes)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), *tails = xmalloc((size_t)n * sizeof *tails), size = 0;
    memcpy(e, envelopes, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_envelope);
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] >= e[i][1]) hi = mid; else lo = mid + 1;
        }
        tails[lo] = e[i][1];
        if (lo == size) size++;
    }
    free(e);
    free(tails);
    return size;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_envelopes(ROWS(2, {5, 4}, {6, 4}, {6, 7}, {2, 3})));
    CHECK_INT(1, max_envelopes(ROWS(2, {1, 1}, {1, 1}, {1, 1})));
    CHECK_INT(5, max_envelopes(ROWS(2, {2, 100}, {3, 200}, {4, 300}, {5, 500}, {5, 400}, {5, 250}, {6, 370}, {6, 360}, {7, 380})));
    CHECK_INT(1, max_envelopes(ROWS(2, {4, 5}, {4, 6}, {4, 7})));
}
