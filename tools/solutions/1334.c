//// h
/*
 * Each of the m roads {a, b, length} links two of the n cities. Returns the city from which the fewest others are at most
 * distance_threshold away; of several the one with the largest number.
 */
int find_the_city(int n, int (*edges)[3], int m, int distance_threshold);
//// v1
/* Returns how many other cities are within the limit; at holds the indices of the roads at each city. */
static int reachable(const Vec *at, int (*edges)[3], int n, int start, int limit) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    Heap queue = {0}; /* distance and city */
    int found = -1;   /* the start itself does not count */
    heap_push(&queue, 0, 0, start);
    while (queue.len > 0) {
        HeapItem top = heap_pop(&queue);
        int city = (int)top.value;
        if (done[city]) continue;
        done[city] = true;
        found++;
        for (int i = 0; i < at[city].len; i++) {
            const int *road = edges[at[city].data[i]];
            int to = road[0] == city ? road[1] : road[0];
            if (!done[to] && top.key + road[2] <= limit) heap_push(&queue, top.key + road[2], 0, to);
        }
    }
    free(done);
    heap_free(&queue);
    return found;
}

int find_the_city(int n, int (*edges)[3], int m, int distance_threshold) {
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    int best = -1, fewest = n;
    for (int i = 0; i < n; i++) {
        int near = reachable(at, edges, n, i, distance_threshold);
        if (near > fewest) continue;
        fewest = near;
        best = i;
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
    return best;
}
//// v2
int find_the_city(int n, int (*edges)[3], int m, int distance_threshold) {
    int (*d)[n] = xmalloc((size_t)n * sizeof *d), best = -1, fewest = n;
    for (int i = 0; i < n * n; i++) d[i / n][i % n] = i / n == i % n ? 0 : 1000000000;
    for (int i = 0; i < m; i++) d[edges[i][0]][edges[i][1]] = d[edges[i][1]][edges[i][0]] = edges[i][2];
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) d[i][j] = imin(d[i][j], d[i][k] + d[k][j]);
        }
    }
    for (int i = 0; i < n; i++) {
        int near = 0;
        for (int j = 0; j < n; j++) near += i != j && d[i][j] <= distance_threshold;
        if (near > fewest) continue;
        fewest = near;
        best = i;
    }
    free(d);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_the_city(4, ROWS(3, {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}), 4));
    CHECK_INT(0, find_the_city(5, ROWS(3, {0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}), 2));
    CHECK_INT(2, find_the_city(3, ROWS(3, {0, 1, 1}), 5));
}
