//// h
/*
 * Request i arrives at arrival[i] (rising) and takes load[i]. It goes to server i % k or, if this one is busy, to the next
 * free one in the circle; if there is none, it is dropped. Returns the servers with the most requests. The caller frees the
 * result.
 */
Vec busiest_servers(int k, const int *arrival, const int *load, int n);
//// v1
Vec busiest_servers(int k, const int *arrival, const int *load, int n) {
    int *free_at = xcalloc((size_t)k, sizeof *free_at), *handled = xcalloc((size_t)k, sizeof *handled), most = 0;
    for (int i = 0; i < n; i++) {
        for (int step = 0; step < k; step++) {
            int s = (i + step) % k;
            if (free_at[s] > arrival[i]) continue;
            free_at[s] = arrival[i] + load[i];
            most = imax(most, ++handled[s]);
            break;
        }
    }
    Vec out = {0};
    for (int s = 0; s < k; s++) {
        if (handled[s] == most) vec_push(&out, s);
    }
    free(free_at);
    free(handled);
    return out;
}
//// v2
Vec busiest_servers(int k, const int *arrival, const int *load, int n) {
    Heap idle = {0}, busy = {0}; /* idle: number of the next request that asks for the server; busy: end time and server */
    int *handled = xcalloc((size_t)k, sizeof *handled), most = 0;
    for (int s = 0; s < k; s++) heap_push(&idle, s, 0, 0);
    for (int i = 0; i < n; i++) {
        while (busy.len > 0 && heap_top(&busy).key <= arrival[i]) {
            int s = (int)heap_pop(&busy).value;
            heap_push(&idle, i + (s - i % k + k) % k, 0, 0);
        }
        if (idle.len == 0) continue;
        int server = (int)(heap_pop(&idle).key % k);
        heap_push(&busy, (long long)arrival[i] + load[i], 0, server);
        most = imax(most, ++handled[server]);
    }
    Vec out = {0};
    for (int s = 0; s < k; s++) {
        if (handled[s] == most) vec_push(&out, s);
    }
    heap_free(&idle);
    heap_free(&busy);
    free(handled);
    return out;
}
//// sub
Sorted set and heap => Two heaps
A heap releases finished servers; a sorted set finds the next free one in the circle. => One heap releases finished servers, the other one finds the next free one in the circle.
**Two structures.** Busy servers lie in a heap by their end time. Before each request, all servers that have finished return to the sorted set of free ones. There, `ceiling(i % k)` is the next free server; if there is none, the circle continues with the smallest. => **Turn instead of number.** Busy servers lie in a heap by their end time. Before each request, all servers that have finished move to the heap of free ones. There, the key of server `s` is its next turn: the first request number `r >= i` with `r % k = s`. So the smallest key belongs to the next free server in the circle. Keys never get out of date, because request `i` itself takes the server with the key `i` if there is one.
between the two structures. => between the two heaps.
//// test
TEST(examples) {
    CHECK_VEC("[1]", busiest_servers(3, (int[]){1, 2, 3, 4, 5}, INTS(5, 2, 3, 3, 3)));
    CHECK_VEC("[0]", busiest_servers(3, (int[]){1, 2, 3, 4}, INTS(1, 2, 1, 2)));
    CHECK_VEC("[0,1,2]", busiest_servers(3, (int[]){1, 2, 3}, INTS(10, 12, 11)));
    CHECK_VEC("[1]", busiest_servers(3, (int[]){1, 2, 3, 4, 8, 9, 10}, INTS(5, 2, 10, 3, 1, 2, 2)));
}

TEST(matches_scan) {
    enum { SERVERS = 7, REQUESTS = 800 };
    int arrival[REQUESTS], load[REQUESTS], free_at[SERVERS] = {0}, handled[SERVERS] = {0}, most = 0, time = 0;
    unsigned seed = 5;
    for (int i = 0; i < REQUESTS; i++) {
        seed = seed * 1103515245u + 12345u;
        arrival[i] = time += 1 + (int)(seed / 65536 % 3);
        seed = seed * 1103515245u + 12345u;
        load[i] = 1 + (int)(seed / 65536 % 24);
        for (int step = 0; step < SERVERS; step++) {
            int s = (i + step) % SERVERS;
            if (free_at[s] > time) continue;
            free_at[s] = time + load[i];
            most = imax(most, ++handled[s]);
            break;
        }
    }
    Vec busiest = busiest_servers(SERVERS, arrival, load, REQUESTS);
    int next = 0;
    for (int s = 0; s < SERVERS; s++) {
        if (handled[s] == most) CHECK_INT(s, next < busiest.len ? busiest.data[next++] : -1);
    }
    CHECK_INT(next, busiest.len);
    vec_free(&busiest);
}
