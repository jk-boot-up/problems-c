//// h
/*
 * A tree has the nodes 0 to n - 1 and n - 1 edges. Alice walks from node 0 to a leaf, Bob from his node to node 0, one edge
 * per second. Who comes to a node first gets its amount (which can be negative); at the same time, each gets half. Returns
 * the largest amount for Alice.
 */
int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n);
//// v1
static void explore(const Vec *near, int *parent, int *depth, int node, int from) {
    parent[node] = from;
    depth[node] = from < 0 ? 0 : depth[from] + 1;
    for (int i = 0; i < near[node].len; i++) {
        if (near[node].data[i] != from) explore(near, parent, depth, near[node].data[i], node);
    }
}

int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *parent = xmalloc((size_t)n * sizeof *parent), *depth = xmalloc((size_t)n * sizeof *depth);
    int *bob_time = xmalloc((size_t)n * sizeof *bob_time), best = INT_MIN;
    explore(near, parent, depth, 0, -1);
    for (int i = 0; i < n; i++) bob_time[i] = n; /* never */
    for (int node = bob, time = 0; node >= 0; node = parent[node]) bob_time[node] = time++;
    for (int leaf = 1; leaf < n; leaf++) {
        if (near[leaf].len > 1) continue;
        int income = 0;
        for (int node = leaf; node >= 0; node = parent[node]) {
            if (depth[node] < bob_time[node]) income += amount[node];
            else if (depth[node] == bob_time[node]) income += amount[node] / 2;
        }
        best = imax(best, income);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(depth);
    free(bob_time);
    return best;
}
//// v2
int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *parent = xmalloc((size_t)n * sizeof *parent), *depth = xcalloc((size_t)n, sizeof *depth);
    int *order = xcalloc((size_t)n, sizeof *order), *income = copy_ints(amount, n); /* order: from the root down */
    parent[0] = -1;
    for (int i = 0, found = 1; i < n; i++) {
        int node = order[i];
        for (int k = 0; k < near[node].len; k++) {
            int to = near[node].data[k];
            if (to == parent[node]) continue;
            parent[to] = node;
            depth[to] = depth[node] + 1;
            order[found++] = to;
        }
    }
    for (int node = bob, time = 0; node >= 0 && time <= depth[node]; node = parent[node], time++) {
        income[node] = time < depth[node] ? 0 : income[node] / 2;
    }
    int best = INT_MIN;
    for (int i = 1; i < n; i++) {
        int node = order[i];
        income[node] += income[parent[node]];
        if (near[node].len == 1) best = imax(best, income[node]);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(depth);
    free(order);
    free(income);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, most_profitable_path((int[][2]){{0, 1}, {1, 2}, {1, 3}, {3, 4}}, 3, INTS(-2, 4, 2, -4, 6)));
    CHECK_INT(-7280, most_profitable_path((int[][2]){{0, 1}}, 1, INTS(-7280, 2350)));
    CHECK_INT(14, most_profitable_path((int[][2]){{0, 1}, {1, 2}, {0, 3}}, 2, INTS(4, 20, 6, 2)));
}
