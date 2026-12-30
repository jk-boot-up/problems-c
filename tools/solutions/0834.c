//// h
/* A tree has the nodes 0 to n - 1 and n - 1 edges. Writes for each node the sum of its distances to all others to out. */
void sum_of_distances_in_tree(int n, int (*edges)[2], int *out);
//// v1
void sum_of_distances_in_tree(int n, int (*edges)[2], int *out) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *distance = xmalloc((size_t)n * sizeof *distance), *queue = xmalloc((size_t)n * sizeof *queue);
    for (int start = 0; start < n; start++) {
        int head = 0, tail = 0;
        for (int i = 0; i < n; i++) distance[i] = -1;
        distance[start] = out[start] = 0;
        queue[tail++] = start;
        while (head < tail) {
            int node = queue[head++];
            out[start] += distance[node];
            for (int i = 0; i < near[node].len; i++) {
                int to = near[node].data[i];
                if (distance[to] >= 0) continue;
                distance[to] = distance[node] + 1;
                queue[tail++] = to;
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(distance);
    free(queue);
}
//// v2
void sum_of_distances_in_tree(int n, int (*edges)[2], int *out) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *parent = xmalloc((size_t)n * sizeof *parent), *size = xmalloc((size_t)n * sizeof *size); /* size of each subtree */
    int *order = xcalloc((size_t)n, sizeof *order), found = 1; /* from the root 0 down */
    parent[0] = -1;
    for (int i = 0; i < n; i++) {
        int node = order[i];
        size[i] = 1;
        for (int k = 0; k < near[node].len; k++) {
            int child = near[node].data[k];
            if (child == parent[node]) continue;
            parent[child] = node;
            order[found++] = child;
        }
    }
    out[0] = 0;
    for (int i = n - 1; i > 0; i--) {
        size[parent[order[i]]] += size[order[i]];
        out[0] += size[order[i]]; /* each node of this subtree uses the edge to the parent */
    }
    for (int i = 1; i < n; i++) out[order[i]] = out[parent[order[i]]] + n - 2 * size[order[i]];
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(size);
    free(order);
}
//// test
TEST(examples) {
    int out[6];
    sum_of_distances_in_tree(6, (int[][2]){{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}}, out);
    CHECK_ARR(out, 6, 8, 12, 6, 10, 10, 10);
    sum_of_distances_in_tree(1, NULL, out);
    CHECK_ARR(out, 1, 0);
    sum_of_distances_in_tree(2, (int[][2]){{1, 0}}, out);
    CHECK_ARR(out, 2, 1, 1);
    sum_of_distances_in_tree(4, (int[][2]){{0, 1}, {1, 2}, {0, 3}}, out);
    CHECK_ARR(out, 4, 4, 4, 6, 6);
}
