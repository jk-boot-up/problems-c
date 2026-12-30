//// h
/*
 * The n - 1 edges form a tree; each edge takes one second. Returns the shortest time to start at node 0, visit all nodes
 * with an apple and come back.
 */
int min_time(int n, int (*edges)[2], const bool *has_apple);
//// v1
/* Returns the time needed inside the subtree of the node. */
static int subtree_time(const Vec *graph, const bool *has_apple, int node, int parent) {
    int total = 0;
    for (int i = 0; i < graph[node].len; i++) {
        int child = graph[node].data[i];
        if (child == parent) continue;
        int inside = subtree_time(graph, has_apple, child, node);
        if (inside > 0 || has_apple[child]) total += inside + 2;
    }
    return total;
}

int min_time(int n, int (*edges)[2], const bool *has_apple) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int total = subtree_time(graph, has_apple, 0, -1);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return total;
}
//// v2
int min_time(int n, int (*edges)[2], const bool *has_apple) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int *parent = xcalloc((size_t)n, sizeof *parent), *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, total = 0;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i];
            if (v == parent[u]) continue;
            parent[v] = u;
            queue[tail++] = v;
        }
    }
    bool *marked = xcalloc((size_t)n, sizeof *marked);
    marked[0] = true;
    for (int i = 0; i < n; i++) {
        for (int u = i; has_apple[i] && !marked[u]; u = parent[u]) {
            marked[u] = true;
            total += 2;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(parent);
    free(queue);
    free(marked);
    return total;
}
//// test
TEST(examples) {
    int tree[][2] = {{0, 1}, {0, 2}, {1, 4}, {1, 5}, {2, 3}, {2, 6}}, small[][2] = {{0, 2}, {0, 3}, {1, 2}};
    bool four[] = {false, false, true, false, true, true, false}, two[] = {false, false, true, false, false, true, false};
    bool none[7] = {false}, one[] = {false, true, false, false};
    CHECK_INT(8, min_time(7, tree, four));
    CHECK_INT(6, min_time(7, tree, two));
    CHECK_INT(0, min_time(7, tree, none));
    CHECK_INT(4, min_time(4, small, one));
}
