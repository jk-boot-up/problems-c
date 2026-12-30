//// h
/*
 * Each of the m roads {a, b, minutes} links two of the n cities in both directions. Every visit of city i costs fees[i].
 * Returns the lowest cost to get from city 0 to city n - 1 in at most max_time minutes, or -1.
 */
int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n);
//// v1
int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n) {
    const int none = 1000000000;
    int (*cost)[n] = xmalloc(((size_t)max_time + 1) * sizeof *cost), best = none; /* cost[t][i]: at city i after t minutes */
    for (int t = 0; t <= max_time; t++) {
        for (int i = 0; i < n; i++) cost[t][i] = none;
    }
    cost[0][0] = fees[0];
    for (int t = 1; t <= max_time; t++) {
        for (int e = 0; e < m; e++) {
            int a = edges[e][0], b = edges[e][1], minutes = edges[e][2];
            if (minutes > t) continue;
            cost[t][b] = imin(cost[t][b], cost[t - minutes][a] + fees[b]);
            cost[t][a] = imin(cost[t][a], cost[t - minutes][b] + fees[a]);
        }
        best = imin(best, cost[t][n - 1]);
    }
    free(cost);
    return best >= none ? -1 : best;
}
//// v2
int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n) {
    Vec *roads = xcalloc((size_t)n, sizeof *roads); /* indices of the edges at each city */
    for (int e = 0; e < m; e++) {
        vec_push(&roads[edges[e][0]], e);
        vec_push(&roads[edges[e][1]], e);
    }
    int *fastest = xmalloc((size_t)n * sizeof *fastest), result = -1;
    for (int i = 0; i < n; i++) fastest[i] = INT_MAX;
    Heap heap = {0}; /* cost, time and city */
    heap_push(&heap, fees[0], 0, 0);
    while (heap.len > 0) {
        HeapItem item = heap_pop(&heap);
        int time = (int)item.key2, city = (int)item.value;
        if (city == n - 1) {
            result = (int)item.key;
            break;
        }
        if (time >= fastest[city]) continue;
        fastest[city] = time;
        for (int i = 0; i < roads[city].len; i++) {
            const int *e = edges[roads[city].data[i]];
            int next = e[0] == city ? e[1] : e[0], arrival = time + e[2];
            if (arrival <= max_time && arrival < fastest[next]) heap_push(&heap, item.key + fees[next], arrival, next);
        }
    }
    for (int i = 0; i < n; i++) vec_free(&roads[i]);
    free(roads);
    free(fastest);
    heap_free(&heap);
    return result;
}
//// test
TEST(examples) {
    int edges[][3] = {{0, 1, 10}, {1, 2, 10}, {2, 5, 10}, {0, 3, 1}, {3, 4, 10}, {4, 5, 15}}, fees[] = {5, 1, 2, 20, 20, 3};
    CHECK_INT(11, min_cost(30, edges, 6, fees, 6));
    CHECK_INT(48, min_cost(29, edges, 6, fees, 6));
    CHECK_INT(-1, min_cost(25, edges, 6, fees, 6));
    CHECK_INT(7, min_cost(5, ROWS(3, {0, 1, 9}, {1, 0, 5}), INTS(3, 4)));
}
