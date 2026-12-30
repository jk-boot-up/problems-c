//// h
/* The n edges join the nodes 1 to n and close one circle. Returns the index of the last edge that can be removed to open it. */
int find_redundant_connection(int (*edges)[2], int n);
//// v1
static bool connected(const Vec *graph, int node, int goal, bool *seen) {
    if (node == goal) return true;
    seen[node] = true;
    for (int i = 0; i < graph[node].len; i++) {
        int next = graph[node].data[i];
        if (!seen[next] && connected(graph, next, goal, seen)) return true;
    }
    return false;
}

int find_redundant_connection(int (*edges)[2], int n) {
    Vec *graph = xcalloc((size_t)n + 1, sizeof *graph); /* the neighbours of each node */
    bool *seen = xmalloc((size_t)(n + 1) * sizeof *seen);
    int redundant = -1;
    for (int i = 0; i < n && redundant < 0; i++) {
        int a = edges[i][0], b = edges[i][1];
        memset(seen, 0, (size_t)(n + 1) * sizeof *seen);
        if (connected(graph, a, b, seen)) redundant = i;
        vec_push(&graph[a], b);
        vec_push(&graph[b], a);
    }
    for (int i = 0; i <= n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    return redundant;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]]; /* shorten the way for later */
        x = parent[x];
    }
    return x;
}

int find_redundant_connection(int (*edges)[2], int n) {
    int *parent = xmalloc((size_t)(n + 1) * sizeof *parent), *size = xmalloc((size_t)(n + 1) * sizeof *size);
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
        size[i] = 1;
    }
    int redundant = -1;
    for (int i = 0; i < n && redundant < 0; i++) {
        int a = find(parent, edges[i][0]), b = find(parent, edges[i][1]);
        if (a == b) {
            redundant = i; /* its ends were joined already */
            continue;
        }
        if (size[a] < size[b]) swap_int(&a, &b);
        parent[b] = a;
        size[a] += size[b];
    }
    free(parent);
    free(size);
    return redundant;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_redundant_connection(ROWS(2, {1, 2}, {1, 3}, {2, 3})));
    CHECK_INT(3, find_redundant_connection(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5})));
}
