//// h
/* Each pair is a cable between two of the computers 0 to n - 1. Returns how many cables must be moved to connect all, or -1. */
int make_connected(int n, int (*connections)[2], int count);
//// v1
int make_connected(int n, int (*connections)[2], int count) {
    if (count < n - 1) return -1;
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[connections[i][0]], connections[i][1]);
        vec_push(&graph[connections[i][1]], connections[i][0]);
    }
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, parts = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        parts++;
        seen[i] = true;
        stack[size++] = i;
        while (size > 0) {
            const Vec *next = &graph[stack[--size]];
            for (int k = 0; k < next->len; k++) {
                if (seen[next->data[k]]) continue;
                seen[next->data[k]] = true;
                stack[size++] = next->data[k];
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(stack);
    return parts - 1;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int make_connected(int n, int (*connections)[2], int count) {
    if (count < n - 1) return -1;
    int *parent = xmalloc((size_t)n * sizeof *parent), parts = n;
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) {
        int a = find(parent, connections[i][0]), b = find(parent, connections[i][1]);
        if (a == b) continue;
        parent[a] = b;
        parts--;
    }
    free(parent);
    return parts - 1;
}
//// test
TEST(examples) {
    CHECK_INT(1, make_connected(4, ROWS(2, {0, 1}, {0, 2}, {1, 2})));
    CHECK_INT(2, make_connected(6, ROWS(2, {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3})));
    CHECK_INT(-1, make_connected(6, ROWS(2, {0, 1}, {0, 2}, {0, 3}, {1, 2})));
    CHECK_INT(0, make_connected(1, NULL, 0));
}
