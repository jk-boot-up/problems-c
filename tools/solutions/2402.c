//// h
/*
 * Each of the m meetings {start, end}, with different starts, takes the free room with the lowest number. If there is none,
 * it waits for the first room and keeps its duration; earlier meetings go first. Returns the room with the most meetings, of
 * several the lowest number.
 */
int most_booked(int n, int (*meetings)[2], int m);
//// v1
int most_booked(int n, int (*meetings)[2], int m) {
    int (*sorted)[2] = xmalloc((size_t)m * sizeof *sorted), *count = xcalloc((size_t)n, sizeof *count), best = 0;
    long long *free_at = xcalloc((size_t)n, sizeof *free_at);
    memcpy(sorted, meetings, (size_t)m * sizeof *sorted);
    qsort(sorted, (size_t)m, sizeof *sorted, cmp_first);
    for (int i = 0; i < m; i++) {
        int start = sorted[i][0], room = 0;
        for (int r = 0; r < n; r++) {
            if (free_at[r] <= start) {
                room = r;
                break;
            }
            if (free_at[r] < free_at[room]) room = r;
        }
        free_at[room] = lmax(free_at[room], start) + sorted[i][1] - start;
        count[room]++;
    }
    for (int r = 1; r < n; r++) {
        if (count[r] > count[best]) best = r;
    }
    free(sorted);
    free(count);
    free(free_at);
    return best;
}
//// v2
int most_booked(int n, int (*meetings)[2], int m) {
    int (*sorted)[2] = xmalloc((size_t)m * sizeof *sorted), *count = xcalloc((size_t)n, sizeof *count), best = 0;
    memcpy(sorted, meetings, (size_t)m * sizeof *sorted);
    qsort(sorted, (size_t)m, sizeof *sorted, cmp_first);
    Heap idle = {0}, busy = {0}; /* room; end time and room */
    for (int r = 0; r < n; r++) heap_push(&idle, r, 0, 0);
    for (int i = 0; i < m; i++) {
        long long start = sorted[i][0], end = sorted[i][1];
        while (busy.len > 0 && heap_top(&busy).key <= start) heap_push(&idle, heap_pop(&busy).key2, 0, 0);
        int room;
        if (idle.len > 0) {
            room = (int)heap_pop(&idle).key;
        } else {
            HeapItem first = heap_pop(&busy);
            room = (int)first.key2;
            end += first.key - start;
        }
        count[room]++;
        heap_push(&busy, end, room, 0);
    }
    for (int r = 1; r < n; r++) {
        if (count[r] > count[best]) best = r;
    }
    free(sorted);
    free(count);
    heap_free(&idle);
    heap_free(&busy);
    return best;
}
//// sub
`free` holds room numbers; => `idle` holds room numbers;
move rooms that have ended to `free`. => move rooms that have ended to `idle`.
//// test
TEST(examples) {
    CHECK_INT(0, most_booked(2, ROWS(2, {0, 10}, {1, 5}, {2, 7}, {3, 4})));
    CHECK_INT(1, most_booked(3, ROWS(2, {1, 20}, {2, 10}, {3, 5}, {4, 9}, {6, 8})));
    CHECK_INT(0, most_booked(4, ROWS(2, {18, 19}, {3, 12}, {17, 19}, {2, 13}, {7, 10})));
    CHECK_INT(0, most_booked(1, ROWS(2, {5, 6})));
}
