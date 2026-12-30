//// h
/* Returns the fewest intervals {start, end} to remove so that the others do not overlap; touching is allowed. */
int erase_overlap_intervals(int (*intervals)[2], int n);
//// v1
int erase_overlap_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    int best = 0;
    int *keep = xmalloc((size_t)n * sizeof *keep); /* most intervals of a chain that ends with this one */
    for (int i = 0; i < n; i++) {
        keep[i] = 1;
        for (int j = 0; j < i; j++) {
            if (sorted[j][1] <= sorted[i][0]) keep[i] = imax(keep[i], keep[j] + 1);
        }
        best = imax(best, keep[i]);
    }
    free(keep);
    free(sorted);
    return n - best;
}
//// v2
static int by_end(const void *a, const void *b) {
    int x = ((const int *)a)[1], y = ((const int *)b)[1];
    return (x > y) - (x < y);
}

int erase_overlap_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_end);
    int removed = 0, end = INT_MIN;
    for (int i = 0; i < n; i++) {
        if (sorted[i][0] >= end) end = sorted[i][1];
        else removed++;
    }
    free(sorted);
    return removed;
}
//// test
TEST(examples) {
    CHECK_INT(1, erase_overlap_intervals(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 3})));
    CHECK_INT(2, erase_overlap_intervals(ROWS(2, {1, 2}, {1, 2}, {1, 2})));
    CHECK_INT(0, erase_overlap_intervals(ROWS(2, {1, 2}, {2, 3})));
}
