//// h
/* The n - 1 edges form a tree with the nodes 0 to n - 1. Returns all nodes that give the lowest tree when used as root. */
Vec find_min_height_trees(int n, int (*edges)[2]);
//// v1
static int height(const Vec *graph, int x, int parent) {
    int h = 0;
    for (int i = 0; i < graph[x].len; i++) {
        if (graph[x].data[i] != parent) h = imax(h, 1 + height(graph, graph[x].data[i], x));
    }
    return h;
}

Vec find_min_height_trees(int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph), best = {0};
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int lowest = n;
    for (int i = 0; i < n; i++) {
        int h = height(graph, i, -1);
        if (h < lowest) {
            lowest = h;
            best.len = 0;
        }
        if (h == lowest) vec_push(&best, i);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return best;
}
//// v2
Vec find_min_height_trees(int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int *degree = xmalloc((size_t)n * sizeof *degree), *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    for (int i = 0; i < n; i++) {
        degree[i] = graph[i].len;
        if (degree[i] <= 1) queue[tail++] = i;
    }
    while (n - head > 2) { /* removes one layer of leaves */
        for (int layer_end = tail; head < layer_end; head++) {
            const Vec *next = &graph[queue[head]];
            for (int i = 0; i < next->len; i++) {
                if (--degree[next->data[i]] == 1) queue[tail++] = next->data[i];
            }
        }
    }
    Vec centre = vec_copy(queue + head, tail - head);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(degree);
    free(queue);
    return centre;
}
//// test
static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[1]", find_min_height_trees(4, (int[][2]){{1, 0}, {1, 2}, {1, 3}}));
    CHECK_VEC("[3,4]", sorted(find_min_height_trees(6, (int[][2]){{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}})));
    CHECK_VEC("[0]", find_min_height_trees(1, NULL));
    CHECK_VEC("[0,1]", sorted(find_min_height_trees(2, (int[][2]){{0, 1}})));
}
