//// h
/*
 * The m connections link power stations 1 to c into grids. The query {2, x} switches station x off. {1, x} asks who does the
 * maintenance of x: x itself, or if it is off the smallest running station of its grid, or -1. Returns all answers.
 */
Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count);
//// v1
static int smallest_running(const Vec *near, int c, const bool *off, int start) {
    bool *seen = xcalloc((size_t)c + 1, sizeof *seen);
    int *queue = xmalloc((size_t)c * sizeof *queue), head = 0, tail = 0, best = -1;
    queue[tail++] = start;
    seen[start] = true;
    while (head < tail) {
        int x = queue[head++];
        if (!off[x] && (best < 0 || x < best)) best = x;
        for (int i = 0; i < near[x].len; i++) {
            int y = near[x].data[i];
            if (seen[y]) continue;
            seen[y] = true;
            queue[tail++] = y;
        }
    }
    free(seen);
    free(queue);
    return best;
}

Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count) {
    Vec *near = xcalloc((size_t)c + 1, sizeof *near), answers = {0};
    for (int i = 0; i < m; i++) {
        vec_push(&near[connections[i][0]], connections[i][1]);
        vec_push(&near[connections[i][1]], connections[i][0]);
    }
    bool *off = xcalloc((size_t)c + 1, sizeof *off);
    for (int q = 0; q < count; q++) {
        int x = queries[q][1];
        if (queries[q][0] == 2) off[x] = true;
        else vec_push(&answers, off[x] ? smallest_running(near, c, off, x) : x);
    }
    for (int i = 0; i <= c; i++) vec_free(&near[i]);
    free(near);
    free(off);
    return answers;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count) {
    size_t size = (size_t)c + 1;
    int *parent = xmalloc(size * sizeof *parent), *next = xcalloc(size, sizeof *next);
    Vec *members = xcalloc(size, sizeof *members), answers = {0}; /* the stations of each grid in ascending order */
    bool *off = xcalloc(size, sizeof *off);
    for (int i = 0; i <= c; i++) parent[i] = i;
    for (int i = 0; i < m; i++) parent[find(parent, connections[i][0])] = find(parent, connections[i][1]);
    for (int i = 1; i <= c; i++) vec_push(&members[find(parent, i)], i);
    for (int q = 0; q < count; q++) {
        int x = queries[q][1];
        if (queries[q][0] == 2) {
            off[x] = true;
        } else if (!off[x]) {
            vec_push(&answers, x);
        } else {
            int grid = find(parent, x);
            const Vec *list = &members[grid];
            while (next[grid] < list->len && off[list->data[next[grid]]]) next[grid]++;
            vec_push(&answers, next[grid] < list->len ? list->data[next[grid]] : -1);
        }
    }
    for (int i = 0; i <= c; i++) vec_free(&members[i]);
    free(members);
    free(parent);
    free(next);
    free(off);
    return answers;
}
//// test
TEST(examples) {
    CHECK_VEC("[3,2,3]", process_queries(5, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5}),
                                         ROWS(2, {1, 3}, {2, 1}, {1, 1}, {2, 2}, {1, 2})));
    CHECK_VEC("[1,-1]", process_queries(3, NULL, 0, ROWS(2, {1, 1}, {2, 1}, {1, 1})));
    CHECK_VEC("[4,4,-1]", process_queries(4, ROWS(2, {1, 3}, {4, 2}), ROWS(2, {2, 2}, {1, 2}, {1, 4}, {2, 4}, {1, 2})));
}
