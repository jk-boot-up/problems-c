//// h
/*
 * Task j arrives in second j and needs tasks[j] seconds. The next waiting task goes to the free server with the smallest
 * weight (then index); if none is free, it waits. Writes the index of the server for each of the m tasks to out.
 */
void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out);
//// v1
void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out) {
    long long *free_at = xcalloc((size_t)n, sizeof *free_at), time = 0;
    for (int j = 0; j < m; j++) {
        long long earliest = LLONG_MAX;
        for (int i = 0; i < n; i++) earliest = lmin(earliest, free_at[i]);
        time = lmax(lmax(time, j), earliest);
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (free_at[i] <= time && (best < 0 || servers[i] < servers[best])) best = i;
        }
        out[j] = best;
        free_at[best] = time + tasks[j];
    }
    free(free_at);
}
//// v2
void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out) {
    Heap idle = {0}, busy = {0}; /* idle: weight and index; busy: finishing time, and index as value */
    long long time = 0;
    for (int i = 0; i < n; i++) heap_push(&idle, servers[i], i, 0);
    for (int j = 0; j < m; j++) {
        time = lmax(time, j);
        if (idle.len == 0) time = lmax(time, heap_top(&busy).key);
        while (busy.len > 0 && heap_top(&busy).key <= time) {
            long long i = heap_pop(&busy).value;
            heap_push(&idle, servers[i], i, 0);
        }
        out[j] = (int)heap_pop(&idle).key2;
        heap_push(&busy, time + tasks[j], 0, out[j]);
    }
    heap_free(&idle);
    heap_free(&busy);
}
//// test
TEST(examples) {
    int out[7];
    assign_tasks(INTS(3, 3, 2), INTS(1, 2, 3, 2, 1, 2), out);
    CHECK_ARR(out, 6, 2, 2, 0, 2, 1, 2);
    assign_tasks(INTS(5, 1, 4, 3, 2), INTS(2, 1, 2, 4, 5, 2, 1), out);
    CHECK_ARR(out, 7, 1, 4, 1, 4, 1, 3, 2);
    assign_tasks(INTS(7), INTS(5, 5, 5), out);
    CHECK_ARR(out, 3, 0, 0, 0);
}
