//// h
/*
 * A cake of height h and width w is cut at the given distances from the top (m cuts) and from the left (n cuts). Returns the
 * area of the largest piece modulo 1,000,000,007.
 */
int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n);
//// v1
/* Returns the n cuts and both edges, sorted. The caller frees them. */
static int *edges(int size, const int *cuts, int n) {
    int *all = xmalloc(((size_t)n + 2) * sizeof *all);
    memcpy(all, cuts, (size_t)n * sizeof *all);
    all[n] = 0;
    all[n + 1] = size;
    sort_ints(all, n + 2);
    return all;
}

int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n) {
    int *rows = edges(h, horizontal_cuts, m), *cols = edges(w, vertical_cuts, n);
    long long best = 0;
    for (int r = 1; r < m + 2; r++) {
        for (int c = 1; c < n + 2; c++) best = lmax(best, (long long)(rows[r] - rows[r - 1]) * (cols[c] - cols[c - 1]));
    }
    free(rows);
    free(cols);
    return (int)(best % 1000000007);
}
//// v2
/* Returns the largest distance between neighbouring cuts or edges. */
static int widest(int size, const int *cuts, int n) {
    int *sorted = copy_ints(cuts, n), before = 0, best = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        best = imax(best, sorted[i] - before);
        before = sorted[i];
    }
    free(sorted);
    return imax(best, size - before);
}

int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n) {
    return (int)((long long)widest(h, horizontal_cuts, m) * widest(w, vertical_cuts, n) % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(4, max_area(5, 4, INTS(1, 2, 4), INTS(1, 3)));
    CHECK_INT(6, max_area(5, 4, INTS(3, 1), INTS(1)));
    CHECK_INT(9, max_area(5, 4, INTS(3), INTS(3)));
    CHECK_INT(81, max_area(1000000000, 1000000000, INTS(2), INTS(2)));
}
