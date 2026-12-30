//// h
/*
 * Returns the size of the smallest set of integers that contains at least two from each of the n intervals {start, end}
 * (start < end).
 */
int intersection_size_two(int (*intervals)[2], int n);
//// v1
/* Orders by falling start, then by rising end. */
static int cmp_interval(const void *a, const void *b) {
    int start = cmp_int(b, a);
    return start != 0 ? start : cmp_int((const int *)a + 1, (const int *)b + 1);
}

int intersection_size_two(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), *needed = xmalloc((size_t)n * sizeof *needed), size = 0;
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) needed[i] = 2;
    for (int i = 0; i < n; i++) {
        int amount = needed[i];
        size += amount;
        for (int point = sorted[i][0]; point < sorted[i][0] + amount; point++) {
            for (int j = i; j < n; j++) needed[j] -= needed[j] > 0 && point <= sorted[j][1];
        }
    }
    free(sorted);
    free(needed);
    return size;
}
//// v2
/* Orders by rising end, then by falling start. */
static int cmp_interval(const void *a, const void *b) {
    int end = cmp_int((const int *)a + 1, (const int *)b + 1);
    return end != 0 ? end : cmp_int(b, a);
}

int intersection_size_two(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), size = 0;
    int second = -1, last = -1; /* the two largest chosen points */
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) {
        int start = sorted[i][0], end = sorted[i][1];
        if (start <= second) continue;
        size += start <= last ? 1 : 2;
        second = start <= last ? last : end - 1;
        last = end;
    }
    free(sorted);
    return size;
}
//// test
TEST(examples) {
    CHECK_INT(5, intersection_size_two(ROWS(2, {1, 3}, {3, 7}, {8, 9})));
    CHECK_INT(3, intersection_size_two(ROWS(2, {1, 3}, {1, 4}, {2, 5}, {3, 5})));
    CHECK_INT(5, intersection_size_two(ROWS(2, {1, 2}, {2, 3}, {2, 4}, {4, 5})));
    CHECK_INT(2, intersection_size_two(ROWS(2, {0, 1})));
}
