//// h
/*
 * Puts the nodes 1 to n of a graph with m edges into groups with the numbers 1, 2, ... so that each edge links neighbouring
 * groups. Returns the largest possible number of groups, or -1 if this cannot be done.
 */
int magnificent_sets(int n, int (*edges)[2], int m);
//// v1
int magnificent_sets(int n, int (*edges)[2], int m) {
    const int far = 1000000;
    int (*d)[n] = xmalloc((size_t)n * sizeof *d), total = 0;
    for (int i = 0; i < n * n; i++) d[i / n][i % n] = i / n == i % n ? 0 : far;
    for (int e = 0; e < m; e++) d[edges[e][0] - 1][edges[e][1] - 1] = d[edges[e][1] - 1][edges[e][0] - 1] = 1;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) d[i][j] = imin(d[i][j], d[i][k] + d[k][j]);
        }
    }
    bool *done = xcalloc((size_t)n, sizeof *done), possible = true;
    for (int i = 0; i < n && possible; i++) {
        for (int e = 0; e < m; e++) {
            int a = d[i][edges[e][0] - 1];
            if (a < far && a == d[i][edges[e][1] - 1]) possible = false;
        }
        if (done[i]) continue;
        int longest = 0; /* within the component of node i */
        for (int a = 0; a < n; a++) {
            if (d[i][a] == far) continue;
            done[a] = true;
            for (int b = 0; b < n; b++) {
                if (d[a][b] < far) longest = imax(longest, d[a][b]);
            }
        }
        total += longest + 1;
    }
    free(d);
    free(done);
    return possible ? total : -1;
}
//// v2
int magnificent_sets(int n, int (*edges)[2], int m) {
    size_t size = (size_t)n + 1;
    Vec *near = xcalloc(size, sizeof *near);
    for (int e = 0; e < m; e++) {
        vec_push(&near[edges[e][0]], edges[e][1]);
        vec_push(&near[edges[e][1]], edges[e][0]);
    }
    int *best = xcalloc(size, sizeof *best); /* by the smallest node of the component */
    int *level = xmalloc(size * sizeof *level), *queue = xmalloc(size * sizeof *queue), total = 0;
    bool possible = true;
    for (int start = 1; start <= n && possible; start++) {
        memset(level, 0, size * sizeof *level);
        int smallest = start, tail = 0;
        queue[tail++] = start;
        level[start] = 1;
        for (int head = 0; head < tail; head++) {
            int node = queue[head];
            smallest = imin(smallest, node);
            for (int i = 0; i < near[node].len; i++) {
                int to = near[node].data[i];
                if (level[to] == level[node]) possible = false;
                if (level[to] > 0) continue;
                level[to] = level[node] + 1;
                queue[tail++] = to;
            }
        }
        best[smallest] = imax(best[smallest], level[queue[tail - 1]]);
    }
    for (int i = 0; i <= n; i++) {
        total += best[i];
        vec_free(&near[i]);
    }
    free(near);
    free(best);
    free(level);
    free(queue);
    return possible ? total : -1;
}
//// test
TEST(examples) {
    CHECK_INT(4, magnificent_sets(6, ROWS(2, {1, 2}, {1, 4}, {1, 5}, {2, 6}, {2, 3}, {4, 6})));
    CHECK_INT(-1, magnificent_sets(3, ROWS(2, {1, 2}, {2, 3}, {3, 1})));
    CHECK_INT(5, magnificent_sets(5, ROWS(2, {1, 2}, {3, 4})));
    CHECK_INT(3, magnificent_sets(4, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 1})));
}
