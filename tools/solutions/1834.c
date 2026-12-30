//// h
/*
 * Task i arrives at time tasks[i][0] and takes tasks[i][1]. A free processor starts the shortest waiting task, the one with
 * the smallest index if several. Writes the n indices in the order of processing to order.
 */
void get_order(int (*tasks)[2], int n, int *order);
//// v1
void get_order(int (*tasks)[2], int n, int *order) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    long long time = 0;
    for (int k = 0; k < n;) {
        int best = -1, earliest = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
            earliest = imin(earliest, tasks[i][0]);
            if (tasks[i][0] <= time && (best < 0 || tasks[i][1] < tasks[best][1])) best = i;
        }
        if (best < 0) { /* nothing to do yet */
            time = earliest;
            continue;
        }
        done[best] = true;
        order[k++] = best;
        time += tasks[best][1];
    }
    free(done);
}
//// v2
void get_order(int (*tasks)[2], int n, int *order) {
    int (*arrivals)[2] = xmalloc((size_t)n * sizeof *arrivals), next = 0; /* {time, index} */
    for (int i = 0; i < n; i++) {
        arrivals[i][0] = tasks[i][0];
        arrivals[i][1] = i;
    }
    qsort(arrivals, (size_t)n, sizeof *arrivals, cmp_first);
    Heap ready = {0}; /* duration and index of the waiting tasks */
    long long time = 0;
    for (int done = 0; done < n;) {
        for (; next < n && arrivals[next][0] <= time; next++) {
            int task = arrivals[next][1];
            heap_push(&ready, tasks[task][1], task, 0);
        }
        if (ready.len == 0) { /* nothing to do yet */
            time = arrivals[next][0];
            continue;
        }
        HeapItem task = heap_pop(&ready);
        order[done++] = (int)task.key2;
        time += task.key;
    }
    free(arrivals);
    heap_free(&ready);
}
//// test
TEST(examples) {
    int order[5];
    get_order(ROWS(2, {1, 2}, {2, 4}, {3, 2}, {4, 1}), order);
    CHECK_ARR(order, 4, 0, 2, 3, 1);
    get_order(ROWS(2, {7, 10}, {7, 12}, {7, 5}, {7, 4}, {7, 2}), order);
    CHECK_ARR(order, 5, 4, 3, 2, 0, 1);
    get_order(ROWS(2, {20, 1}, {1, 2}), order);
    CHECK_ARR(order, 2, 1, 0);
}
