//// h
/* Returns how many of the n different intervals {start, end} are not covered by another one. */
int remove_covered_intervals(int (*intervals)[2], int n);
//// v1
int remove_covered_intervals(int (*intervals)[2], int n) {
    int left = 0;
    for (int i = 0; i < n; i++) {
        bool covered = false;
        for (int j = 0; j < n; j++) {
            covered |= i != j && intervals[j][0] <= intervals[i][0] && intervals[i][1] <= intervals[j][1];
        }
        left += !covered;
    }
    return left;
}
//// v2
/* Orders by rising start, then by falling end. */
static int cmp_interval(const void *a, const void *b) {
    int start = cmp_int(a, b);
    return start != 0 ? start : cmp_int((const int *)b + 1, (const int *)a + 1);
}

int remove_covered_intervals(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), left = 0, end = 0;
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) {
        if (sorted[i][1] <= end) continue;
        end = sorted[i][1];
        left++;
    }
    free(sorted);
    return left;
}
//// test
TEST(examples) {
    CHECK_INT(2, remove_covered_intervals(ROWS(2, {1, 4}, {3, 6}, {2, 8})));
    CHECK_INT(1, remove_covered_intervals(ROWS(2, {1, 4}, {2, 3})));
    CHECK_INT(1, remove_covered_intervals(ROWS(2, {1, 2}, {1, 4}, {3, 4})));
    CHECK_INT(2, remove_covered_intervals(ROWS(2, {1, 3}, {3, 5})));
}
