//// h
/*
 * Without their directions, the n - 1 edges {from, to} form a tree with the nodes 0 to n - 1. Writes to answer[i] how many
 * edges must be reversed so that all nodes can be reached from i.
 */
void min_edge_reversals(int n, int (*edges)[2], int *answer);
//// v1
/* Each entry of the graph is 2 * node + cost; going against an edge costs one reversal. */
static int walk(const Vec *graph, int node, int parent) {
    int total = 0;
    for (int i = 0; i < graph[node].len; i++) {
        int next = graph[node].data[i] / 2, cost = graph[node].data[i] % 2;
        if (next != parent) total += cost + walk(graph, next, node);
    }
    return total;
}

void min_edge_reversals(int n, int (*edges)[2], int *answer) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], 2 * edges[i][1]);
        vec_push(&graph[edges[i][1]], 2 * edges[i][0] + 1);
    }
    for (int i = 0; i < n; i++) answer[i] = walk(graph, i, -1);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
}
//// v2
void min_edge_reversals(int n, int (*edges)[2], int *answer) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph); /* 2 * node + cost; going against an edge costs one reversal */
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], 2 * edges[i][1]);
        vec_push(&graph[edges[i][1]], 2 * edges[i][0] + 1);
    }
    size_t size = (size_t)n * sizeof(int);
    int *order = xmalloc(size), *parent = xmalloc(size), *cost = xmalloc(size), tail = 0;
    answer[0] = 0;
    parent[0] = -1;
    order[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int u = order[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i] / 2;
            if (v == parent[u]) continue;
            parent[v] = u;
            cost[v] = graph[u].data[i] % 2;
            answer[0] += cost[v];
            order[tail++] = v;
        }
    }
    for (int i = 1; i < n; i++) { /* only the edge to the parent changes its role */
        int v = order[i];
        answer[v] = answer[parent[v]] + (cost[v] == 0 ? 1 : -1);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(order);
    free(parent);
    free(cost);
}
//// test
TEST(examples) {
    int answer[4];
    min_edge_reversals(4, (int[][2]){{2, 0}, {2, 1}, {1, 3}}, answer);
    CHECK_ARR(answer, 4, 1, 1, 0, 2);
    min_edge_reversals(3, (int[][2]){{1, 2}, {2, 0}}, answer);
    CHECK_ARR(answer, 3, 2, 0, 1);
    min_edge_reversals(2, (int[][2]){{0, 1}}, answer);
    CHECK_ARR(answer, 2, 0, 1);
}
