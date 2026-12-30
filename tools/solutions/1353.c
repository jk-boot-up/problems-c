//// h
/* An event {start, end} can be attended on any one of its days; one event per day. Returns how many can be attended. */
int max_events(int (*events)[2], int n);
//// v1
static int cmp_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

static int find(int *next, int d) {
    while (next[d] != d) d = next[d] = next[next[d]];
    return d;
}

int max_events(int (*events)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), attended = 0;
    memcpy(e, events, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_end);
    int days = e[n - 1][1] + 2, *next = xmalloc((size_t)days * sizeof *next); /* leads to the first free day */
    for (int d = 0; d < days; d++) next[d] = d;
    for (int i = 0; i < n; i++) {
        int day = find(next, e[i][0]);
        if (day > e[i][1]) continue;
        attended++;
        next[day] = day + 1;
    }
    free(e);
    free(next);
    return attended;
}
//// v2
int max_events(int (*events)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), attended = 0;
    memcpy(e, events, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_first);
    Heap ends = {0}; /* last days of the open events */
    for (int i = 0, day = 0; i < n || ends.len > 0;) {
        if (ends.len == 0) day = imax(day, e[i][0]);
        for (; i < n && e[i][0] <= day; i++) heap_push(&ends, e[i][1], 0, 0);
        while (ends.len > 0 && heap_top(&ends).key < day) heap_pop(&ends);
        if (ends.len == 0) continue;
        heap_pop(&ends);
        attended++;
        day++;
    }
    free(e);
    heap_free(&ends);
    return attended;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_events(ROWS(2, {1, 2}, {2, 3}, {3, 4})));
    CHECK_INT(4, max_events(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 2})));
    CHECK_INT(4, max_events(ROWS(2, {1, 4}, {4, 4}, {2, 2}, {3, 4}, {1, 1})));
    CHECK_INT(1, max_events(ROWS(2, {5, 5}, {5, 5})));
}
