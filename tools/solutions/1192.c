//// h
/* The connections join all servers 0 to n - 1. Returns those without which some servers could not reach each other. */
Vec2 critical_connections(int n, int (*connections)[2], int count);
//// v1
Vec2 critical_connections(int n, int (*connections)[2], int count) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[connections[i][0]], connections[i][1]);
        vec_push(&graph[connections[i][1]], connections[i][0]);
    }
    bool *seen = xmalloc((size_t)n * sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack);
    Vec2 critical = {0};
    for (int i = 0; i < count; i++) {
        int a = connections[i][0], b = connections[i][1], size = 0, reached = 1;
        memset(seen, 0, (size_t)n * sizeof *seen);
        seen[0] = true;
        stack[size++] = 0;
        while (size > 0) {
            int u = stack[--size];
            for (int k = 0; k < graph[u].len; k++) {
                int v = graph[u].data[k];
                bool removed = (u == a && v == b) || (u == b && v == a);
                if (removed || seen[v]) continue;
                seen[v] = true;
                reached++;
                stack[size++] = v;
            }
        }
        if (reached < n) vec2_push(&critical, vec_copy(connections[i], 2));
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(stack);
    return critical;
}
//// v2
typedef struct {
    Vec *graph;
    int *order; /* number of the visit, from 1 on; 0 = not visited */
    int *low;   /* smallest number that can be reached from the subtree without the edge to its parent */
    int time;
    Vec2 bridges;
} State;

static void visit(State *s, int u, int parent) {
    s->order[u] = s->low[u] = ++s->time;
    for (int i = 0; i < s->graph[u].len; i++) {
        int v = s->graph[u].data[i];
        if (v == parent) continue;
        if (s->order[v] == 0) visit(s, v, u);
        s->low[u] = imin(s->low[u], s->low[v]);
        if (s->low[v] > s->order[u]) vec2_push(&s->bridges, vec_copy((int[]){u, v}, 2));
    }
}

Vec2 critical_connections(int n, int (*connections)[2], int count) {
    size_t size = (size_t)n;
    State s = {.graph = xcalloc(size, sizeof(Vec)), .order = xcalloc(size, sizeof(int)), .low = xcalloc(size, sizeof(int))};
    for (int i = 0; i < count; i++) {
        vec_push(&s.graph[connections[i][0]], connections[i][1]);
        vec_push(&s.graph[connections[i][1]], connections[i][0]);
    }
    visit(&s, 0, -1);
    for (int i = 0; i < n; i++) vec_free(&s.graph[i]);
    free(s.graph);
    free(s.order);
    free(s.low);
    return s.bridges;
}
//// test
static Vec2 sorted_pairs(Vec2 pairs) {
    for (int i = 0; i < pairs.len; i++) sort_ints(pairs.data[i].data, 2);
    return pairs;
}

TEST(examples) {
    CHECK_VEC2("[[1,3]]", sorted_pairs(critical_connections(4, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {1, 3}))));
    CHECK_VEC2("[[0,1]]", sorted_pairs(critical_connections(2, ROWS(2, {0, 1}))));
    CHECK_VEC2("[]", critical_connections(3, ROWS(2, {0, 1}, {1, 2}, {2, 0})));
    CHECK_VEC2("[[2,3]]", sorted_pairs(critical_connections(6, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}))));
    CHECK_VEC2_ANY("[[0,1],[1,2]]", sorted_pairs(critical_connections(3, ROWS(2, {0, 1}, {1, 2}))));
}
