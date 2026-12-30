//// h
/* The edges join nodes from 0 to n - 1 in both directions. Returns whether there is a way from source to destination. */
bool valid_path(int n, int (*edges)[2], int count, int source, int destination);
//// v1
bool valid_path(int n, int (*edges)[2], int count, int source, int destination) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    seen[source] = true;
    queue[tail++] = source;
    while (head < tail && !seen[destination]) {
        const Vec *next = &graph[queue[head++]];
        for (int i = 0; i < next->len; i++) {
            if (seen[next->data[i]]) continue;
            seen[next->data[i]] = true;
            queue[tail++] = next->data[i];
        }
    }
    bool result = seen[destination];
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(queue);
    return result;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join(int *parent, int *size, int a, int b) {
    a = find(parent, a);
    b = find(parent, b);
    if (a == b) return;
    if (size[a] < size[b]) swap_int(&a, &b); /* the smaller tree goes below the larger one */
    parent[b] = a;
    size[a] += size[b];
}

bool valid_path(int n, int (*edges)[2], int count, int source, int destination) {
    int *parent = xmalloc((size_t)n * sizeof *parent), *size = xmalloc((size_t)n * sizeof *size);
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        size[i] = 1;
    }
    for (int i = 0; i < count; i++) join(parent, size, edges[i][0], edges[i][1]);
    bool result = find(parent, source) == find(parent, destination);
    free(parent);
    free(size);
    return result;
}
//// test
TEST(examples) {
    CHECK(valid_path(3, ROWS(2, {0, 1}, {1, 2}, {2, 0}), 0, 2));
    CHECK(!valid_path(6, ROWS(2, {0, 1}, {0, 2}, {3, 5}, {5, 4}, {4, 3}), 0, 5));
    CHECK(valid_path(1, NULL, 0, 0, 0));
    CHECK(valid_path(5, ROWS(2, {0, 4}, {4, 3}, {3, 1}), 0, 1));
}
