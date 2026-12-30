//// h
/*
 * Each of the n events is {start, end, value}. Attends at most two events; the second one must start after the first one has
 * ended. Returns the largest sum of their values.
 */
int max_two_events(int (*events)[3], int n);
//// v1
int max_two_events(int (*events)[3], int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        best = imax(best, events[i][2]);
        for (int j = 0; j < n; j++) {
            if (events[i][1] < events[j][0]) best = imax(best, events[i][2] + events[j][2]);
        }
    }
    return best;
}
//// v2
static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int max_two_events(int (*events)[3], int n) {
    size_t size = (size_t)n * sizeof *events;
    int (*starting)[3] = xmalloc(size), (*ending)[3] = xmalloc(size); /* sorted by start and by end */
    memcpy(starting, events, size);
    memcpy(ending, events, size);
    qsort(starting, (size_t)n, sizeof *starting, cmp_first);
    qsort(ending, (size_t)n, sizeof *ending, by_end);
    int best = 0, finished = 0; /* finished: best event that ended before */
    for (int i = 0, next = 0; i < n; i++) {
        for (; ending[next][1] < starting[i][0]; next++) finished = imax(finished, ending[next][2]);
        best = imax(best, finished + starting[i][2]);
    }
    free(starting);
    free(ending);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_two_events(ROWS(3, {1, 3, 2}, {4, 5, 2}, {2, 4, 3})));
    CHECK_INT(5, max_two_events(ROWS(3, {1, 3, 2}, {4, 5, 2}, {1, 5, 5})));
    CHECK_INT(8, max_two_events(ROWS(3, {1, 5, 3}, {1, 5, 1}, {6, 6, 5})));
}
