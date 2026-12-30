//// h
/*
 * Node i has the color colors[i], a small letter; the m edges have a direction. Returns the largest number of nodes with the
 * same color on a path, or -1 if there is a cycle.
 */
int largest_path_value(const char *colors, int (*edges)[2], int m);
//// v1
typedef enum { NEW, ON_PATH, FINISHED } State;

/* Computes the counters of node u; returns false if there is a cycle. */
static bool visit(const char *colors, const Vec *next, int (*count)[26], State *state, int u) {
    if (state[u] != NEW) return state[u] == FINISHED;
    state[u] = ON_PATH;
    for (int i = 0; i < next[u].len; i++) {
        int v = next[u].data[i];
        if (!visit(colors, next, count, state, v)) return false;
        for (int c = 0; c < 26; c++) count[u][c] = imax(count[u][c], count[v][c]);
    }
    count[u][colors[u] - 'a']++;
    state[u] = FINISHED;
    return true;
}

int largest_path_value(const char *colors, int (*edges)[2], int m) {
    size_t n = strlen(colors);
    Vec *next = xcalloc(n, sizeof *next);
    for (int i = 0; i < m; i++) vec_push(&next[edges[i][0]], edges[i][1]);
    int (*count)[26] = xcalloc(n, sizeof *count), best = 0; /* largest numbers on paths that start at each node */
    State *state = xcalloc(n, sizeof *state);
    for (size_t u = 0; u < n && best >= 0; u++) {
        bool possible = visit(colors, next, count, state, (int)u);
        for (int c = 0; c < 26; c++) best = possible ? imax(best, count[u][c]) : -1;
    }
    for (size_t u = 0; u < n; u++) vec_free(&next[u]);
    free(next);
    free(count);
    free(state);
    return best;
}
//// v2
int largest_path_value(const char *colors, int (*edges)[2], int m) {
    int n = (int)strlen(colors), tail = 0, best = 0;
    Vec *next = xcalloc((size_t)n, sizeof *next);
    int *open = xcalloc((size_t)n, sizeof *open), *queue = xmalloc((size_t)n * sizeof *queue); /* open: missing predecessors */
    int (*count)[26] = xcalloc((size_t)n, sizeof *count); /* largest numbers on paths that end at each node */
    for (int i = 0; i < m; i++) {
        vec_push(&next[edges[i][0]], edges[i][1]);
        open[edges[i][1]]++;
    }
    for (int u = 0; u < n; u++) {
        if (open[u] == 0) queue[tail++] = u;
    }
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        best = imax(best, ++count[u][colors[u] - 'a']);
        for (int i = 0; i < next[u].len; i++) {
            int v = next[u].data[i];
            for (int c = 0; c < 26; c++) count[v][c] = imax(count[v][c], count[u][c]);
            if (--open[v] == 0) queue[tail++] = v;
        }
    }
    for (int u = 0; u < n; u++) vec_free(&next[u]);
    free(next);
    free(open);
    free(queue);
    free(count);
    return tail == n ? best : -1;
}
//// test
TEST(examples) {
    CHECK_INT(3, largest_path_value("abaca", ROWS(2, {0, 1}, {0, 2}, {2, 3}, {3, 4})));
    CHECK_INT(-1, largest_path_value("a", ROWS(2, {0, 0})));
    CHECK_INT(1, largest_path_value("abc", NULL, 0));
    CHECK_INT(2, largest_path_value("aabb", ROWS(2, {0, 2}, {1, 2}, {2, 3})));
    CHECK_INT(-1, largest_path_value("aaaa", ROWS(2, {0, 1}, {1, 2}, {2, 1}, {2, 3})));
}
