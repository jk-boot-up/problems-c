//// h
/*
 * Each row {u, v, w} is a one-way line from node u to node v with delay w; nodes are 1 to n. Returns when a signal from node
 * k has reached every node, or -1.
 */
int network_delay_time(int (*times)[3], int count, int n, int k);
//// v1
int network_delay_time(int (*times)[3], int count, int n, int k) {
    int unknown = INT_MAX / 2;
    int *arrival = xmalloc((size_t)(n + 1) * sizeof *arrival);
    for (int i = 0; i <= n; i++) arrival[i] = unknown;
    arrival[k] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < count; i++) {
            const int *t = times[i];
            if (arrival[t[0]] + t[2] >= arrival[t[1]]) continue;
            arrival[t[1]] = arrival[t[0]] + t[2];
            changed = true;
        }
    }
    int last = 0;
    for (int i = 1; i <= n; i++) last = imax(last, arrival[i]);
    free(arrival);
    return last >= unknown ? -1 : last;
}
//// v2
int network_delay_time(int (*times)[3], int count, int n, int k) {
    Vec *lines = xcalloc((size_t)n + 1, sizeof *lines); /* lines[u] = the rows that begin at u */
    for (int i = 0; i < count; i++) vec_push(&lines[times[i][0]], i);
    int *dist = xmalloc((size_t)(n + 1) * sizeof *dist);
    for (int i = 0; i <= n; i++) dist[i] = INT_MAX;
    dist[k] = 0;
    bool *done = xcalloc((size_t)n + 1, sizeof *done);
    int settled = 0, latest = 0;
    Heap heap = {0}; /* arrival time -> node */
    heap_push(&heap, 0, 0, k);
    while (heap.len > 0) {
        HeapItem cur = heap_pop(&heap);
        int u = (int)cur.value;
        if (done[u]) continue;
        done[u] = true;
        settled++;
        latest = (int)cur.key;
        for (int i = 0; i < lines[u].len; i++) {
            const int *t = times[lines[u].data[i]];
            if (latest + t[2] >= dist[t[1]]) continue;
            dist[t[1]] = latest + t[2];
            heap_push(&heap, dist[t[1]], 0, t[1]);
        }
    }
    for (int i = 0; i <= n; i++) vec_free(&lines[i]);
    free(lines);
    free(dist);
    free(done);
    heap_free(&heap);
    return settled == n ? latest : -1;
}
//// test
TEST(examples) {
    CHECK_INT(2, network_delay_time(ROWS(3, {2, 1, 1}, {2, 3, 1}, {3, 4, 1}), 4, 2));
    CHECK_INT(1, network_delay_time(ROWS(3, {1, 2, 1}), 2, 1));
    CHECK_INT(-1, network_delay_time(ROWS(3, {1, 2, 1}), 2, 2));
}

TEST(shorter_indirect_path) {
    CHECK_INT(3, network_delay_time(ROWS(3, {1, 2, 5}, {1, 3, 1}, {3, 2, 2}), 3, 1));
}
