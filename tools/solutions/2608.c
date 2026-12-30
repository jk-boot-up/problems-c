//// h
/* Returns the length of the shortest cycle in the graph with n vertices and m edges, or -1. */
int find_shortest_cycle(int n, int (*edges)[2], int m);
//// v1
/* Returns the distance from a to b without the edge between them, or -1; dist and queue have room for n numbers. */
static int distance(const Vec *graph, int n, int a, int b, int *dist, int *queue) {
    int tail = 0;
    for (int i = 0; i < n; i++) dist[i] = i == a ? 0 : -1;
    queue[tail++] = a;
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i];
            if (dist[v] >= 0 || (u == a && v == b)) continue;
            dist[v] = dist[u] + 1;
            queue[tail++] = v;
        }
    }
    return dist[b];
}

int find_shortest_cycle(int n, int (*edges)[2], int m) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    int *dist = xmalloc((size_t)n * sizeof *dist), *queue = xmalloc((size_t)n * sizeof *queue), best = INT_MAX;
    for (int i = 0; i < m; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    for (int i = 0; i < m; i++) {
        int way = distance(graph, n, edges[i][0], edges[i][1], dist, queue);
        if (way > 0) best = imin(best, way + 1);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(dist);
    free(queue);
    return best == INT_MAX ? -1 : best;
}
//// v2
int find_shortest_cycle(int n, int (*edges)[2], int m) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < m; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    size_t size = (size_t)n * sizeof(int);
    int *dist = xmalloc(size), *parent = xmalloc(size), *queue = xmalloc(size), best = INT_MAX;
    for (int s = 0; s < n; s++) {
        int tail = 0;
        for (int i = 0; i < n; i++) dist[i] = i == s ? 0 : -1;
        parent[s] = -1;
        queue[tail++] = s;
        for (int head = 0; head < tail; head++) {
            int u = queue[head];
            for (int i = 0; i < graph[u].len; i++) {
                int v = graph[u].data[i];
                if (dist[v] < 0) {
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    queue[tail++] = v;
                } else if (v != parent[u]) {
                    best = imin(best, dist[u] + dist[v] + 1);
                }
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(dist);
    free(parent);
    free(queue);
    return best == INT_MAX ? -1 : best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_shortest_cycle(7, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 6}, {6, 3})));
    CHECK_INT(-1, find_shortest_cycle(4, ROWS(2, {0, 1}, {0, 2})));
    CHECK_INT(4, find_shortest_cycle(6, ROWS(2, {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 0}, {1, 4})));
}
