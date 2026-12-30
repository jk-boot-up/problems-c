//// h
/*
 * Each of the m roads {a, b, minutes} links two of the n places in both directions. Returns the number of fastest ways from
 * place 0 to place n - 1, modulo 1,000,000,007.
 */
int count_paths(int n, int (*roads)[3], int m);
//// v1
int count_paths(int n, int (*roads)[3], int m) {
    const long long far = LLONG_MAX / 4;
    long long (*time)[n] = xmalloc((size_t)n * sizeof *time), (*ways)[n] = xcalloc((size_t)n, sizeof *ways);
    for (int i = 0; i < n * n; i++) {
        time[i / n][i % n] = i / n == i % n ? 0 : far;
        ways[i / n][i % n] = i / n == i % n;
    }
    for (int i = 0; i < m; i++) {
        int a = roads[i][0], b = roads[i][1];
        time[a][b] = time[b][a] = roads[i][2];
        ways[a][b] = ways[b][a] = 1;
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                long long t = time[i][k] + time[k][j], w = ways[i][k] * ways[k][j] % 1000000007;
                if (i == k || j == k || t >= far || t > time[i][j]) continue;
                ways[i][j] = t < time[i][j] ? w : (ways[i][j] + w) % 1000000007;
                time[i][j] = t;
            }
        }
    }
    int result = (int)ways[0][n - 1];
    free(time);
    free(ways);
    return result;
}
//// v2
int count_paths(int n, int (*roads)[3], int m) {
    Vec *near = xcalloc((size_t)n, sizeof *near); /* indices of the roads at each place */
    for (int i = 0; i < m; i++) {
        vec_push(&near[roads[i][0]], i);
        vec_push(&near[roads[i][1]], i);
    }
    long long *time = xmalloc((size_t)n * sizeof *time);
    int *ways = xcalloc((size_t)n, sizeof *ways);
    for (int i = 0; i < n; i++) time[i] = LLONG_MAX;
    time[0] = 0;
    ways[0] = 1;
    Heap heap = {0}; /* time and place */
    heap_push(&heap, 0, 0, 0);
    while (heap.len > 0) {
        HeapItem item = heap_pop(&heap);
        int node = (int)item.value;
        if (item.key > time[node]) continue;
        for (int i = 0; i < near[node].len; i++) {
            const int *road = roads[near[node].data[i]];
            int to = road[0] == node ? road[1] : road[0];
            long long t = item.key + road[2];
            if (t < time[to]) {
                time[to] = t;
                ways[to] = ways[node];
                heap_push(&heap, t, 0, to);
            } else if (t == time[to]) {
                ways[to] = (ways[to] + ways[node]) % 1000000007;
            }
        }
    }
    int result = ways[n - 1];
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(time);
    free(ways);
    heap_free(&heap);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(4, count_paths(7, ROWS(3, {0, 6, 7}, {0, 1, 2}, {1, 2, 3}, {1, 3, 3}, {6, 3, 3}, {3, 5, 1}, {6, 5, 1}, {2, 5, 1},
                                     {0, 4, 5}, {4, 6, 2})));
    CHECK_INT(1, count_paths(2, ROWS(3, {1, 0, 10})));
    CHECK_INT(1, count_paths(1, NULL, 0));
    CHECK_INT(2, count_paths(4, ROWS(3, {0, 1, 1000000000}, {0, 2, 1000000000}, {1, 3, 1000000000}, {2, 3, 1000000000})));
}
