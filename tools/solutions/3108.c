//// h
/*
 * Each of the m edges is {a, b, weight}. A walk may use edges again and costs the bitwise AND of its weights. Writes the
 * lowest cost of a walk between both nodes of each of the count queries to out, or -1 if there is none.
 */
void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out);
//// v1
void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out) {
    Vec *near = xcalloc((size_t)n, sizeof *near), cost = {0}; /* near: indices of the edges at each node */
    for (int e = 0; e < m; e++) {
        vec_push(&near[edges[e][0]], e);
        vec_push(&near[edges[e][1]], e);
    }
    int *label = xmalloc((size_t)n * sizeof *label), *queue = xmalloc((size_t)n * sizeof *queue);
    for (int i = 0; i < n; i++) label[i] = -1;
    for (int start = 0; start < n; start++) {
        if (label[start] >= 0) continue;
        int all = -1, head = 0, tail = 0; /* all: AND of the weights of this component */
        label[start] = cost.len;
        queue[tail++] = start;
        while (head < tail) {
            int node = queue[head++];
            for (int i = 0; i < near[node].len; i++) {
                const int *e = edges[near[node].data[i]];
                int next = e[0] == node ? e[1] : e[0];
                all &= e[2];
                if (label[next] >= 0) continue;
                label[next] = cost.len;
                queue[tail++] = next;
            }
        }
        vec_push(&cost, all);
    }
    for (int i = 0; i < count; i++) {
        int a = label[query[i][0]], b = label[query[i][1]];
        out[i] = a == b ? cost.data[a] : -1;
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    vec_free(&cost);
    free(label);
    free(queue);
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out) {
    int *parent = xmalloc((size_t)n * sizeof *parent), *cost = xmalloc((size_t)n * sizeof *cost);
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        cost[i] = -1; /* all bits set */
    }
    for (int e = 0; e < m; e++) {
        int a = find(parent, edges[e][0]), b = find(parent, edges[e][1]);
        parent[a] = b;
        cost[b] &= cost[a] & edges[e][2];
    }
    for (int i = 0; i < count; i++) {
        int a = find(parent, query[i][0]);
        out[i] = a == find(parent, query[i][1]) ? cost[a] : -1;
    }
    free(parent);
    free(cost);
}
//// test
TEST(examples) {
    int out[2];
    minimum_cost(5, ROWS(3, {0, 1, 7}, {1, 3, 7}, {1, 2, 1}), ROWS(2, {0, 3}, {3, 4}), out);
    CHECK_ARR(out, 2, 1, -1);
    minimum_cost(3, ROWS(3, {0, 2, 7}, {0, 1, 15}, {1, 2, 6}, {1, 2, 1}), ROWS(2, {1, 2}), out);
    CHECK_ARR(out, 1, 0);
    minimum_cost(2, NULL, 0, ROWS(2, {0, 1}), out);
    CHECK_ARR(out, 1, -1);
    minimum_cost(4, ROWS(3, {0, 1, 6}, {2, 3, 12}, {3, 2, 5}), ROWS(2, {0, 1}, {2, 3}), out);
    CHECK_ARR(out, 2, 6, 4);
}
