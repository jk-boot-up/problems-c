//// h
/*
 * Each of the m edges {a, b, time} links two of the n nodes; a node has at most four. A walk starts and ends at node 0 and
 * takes at most max_time. Returns the largest sum of the values of all visited nodes, each counted once.
 */
int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time);
//// v1
typedef struct {
    int *values, (*edges)[3];
    Vec *at; /* indices of the edges at each node */
    int best;
} Walk;

static void go(Walk *w, int u, int left, int quality) {
    int value = w->values[u];
    w->values[u] = 0; /* the value counts only once */
    quality += value;
    if (u == 0) w->best = imax(w->best, quality);
    for (int i = 0; i < w->at[u].len; i++) {
        const int *e = w->edges[w->at[u].data[i]];
        if (e[2] <= left) go(w, e[0] == u ? e[1] : e[0], left - e[2], quality);
    }
    w->values[u] = value;
}

int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time) {
    Walk w = {copy_ints(values, n), edges, xcalloc((size_t)n, sizeof(Vec)), 0};
    for (int i = 0; i < m; i++) {
        vec_push(&w.at[edges[i][0]], i);
        vec_push(&w.at[edges[i][1]], i);
    }
    go(&w, 0, max_time, 0);
    for (int i = 0; i < n; i++) vec_free(&w.at[i]);
    free(w.at);
    free(w.values);
    return w.best;
}
//// v2
typedef struct {
    const int *values;
    int (*edges)[3];
    Vec *at;            /* indices of the edges at each node */
    int *home, *visits; /* shortest time to node 0; how often each node is on the walk */
    int best;
} Walk;

static void go(Walk *w, int u, int left, int quality) {
    if (w->visits[u]++ == 0) quality += w->values[u];
    w->best = imax(w->best, quality); /* the way home always fits */
    for (int i = 0; i < w->at[u].len; i++) {
        const int *e = w->edges[w->at[u].data[i]];
        int to = e[0] == u ? e[1] : e[0];
        if (left - e[2] >= w->home[to]) go(w, to, left - e[2], quality);
    }
    w->visits[u]--;
}

int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time) {
    Walk w = {values, edges, xcalloc((size_t)n, sizeof(Vec)), xmalloc((size_t)n * sizeof(int)), xcalloc((size_t)n, sizeof(int)), 0};
    for (int i = 0; i < m; i++) {
        vec_push(&w.at[edges[i][0]], i);
        vec_push(&w.at[edges[i][1]], i);
    }
    for (int i = 0; i < n; i++) w.home[i] = INT_MAX;
    Heap queue = {0}; /* time and node */
    heap_push(&queue, 0, 0, 0);
    while (queue.len > 0) {
        HeapItem top = heap_pop(&queue);
        int u = (int)top.value;
        if (w.home[u] <= top.key) continue;
        w.home[u] = (int)top.key;
        for (int i = 0; i < w.at[u].len; i++) {
            const int *e = edges[w.at[u].data[i]];
            heap_push(&queue, top.key + e[2], 0, e[0] == u ? e[1] : e[0]);
        }
    }
    go(&w, 0, max_time, 0);
    for (int i = 0; i < n; i++) vec_free(&w.at[i]);
    free(w.at);
    free(w.home);
    free(w.visits);
    heap_free(&queue);
    return w.best;
}
//// test
TEST(examples) {
    CHECK_INT(75, maximal_path_quality(INTS(0, 32, 10, 43), ROWS(3, {0, 1, 10}, {1, 2, 15}, {0, 3, 10}), 49));
    CHECK_INT(25, maximal_path_quality(INTS(5, 10, 15, 20), ROWS(3, {0, 1, 10}, {1, 2, 10}, {0, 3, 10}), 30));
    CHECK_INT(7, maximal_path_quality(INTS(1, 2, 3, 4), ROWS(3, {0, 1, 10}, {1, 2, 11}, {2, 3, 12}, {1, 3, 13}), 50));
    CHECK_INT(5, maximal_path_quality(INTS(5), NULL, 0, 10));
}
