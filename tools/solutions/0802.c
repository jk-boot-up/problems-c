//// h
/* graph[i] lists where the edges of node i lead. Returns the nodes from which every path ends, in ascending order. */
Vec eventual_safe_nodes(const Vec *graph, int n);
//// v1
Vec eventual_safe_nodes(const Vec *graph, int n) {
    Vec *before = xcalloc((size_t)n, sizeof *before), out = {0};
    int *open = xmalloc((size_t)n * sizeof *open); /* edges to nodes that are not known to be safe */
    int *safe = xmalloc((size_t)n * sizeof *safe), tail = 0;
    for (int i = 0; i < n; i++) {
        open[i] = graph[i].len;
        for (int k = 0; k < graph[i].len; k++) vec_push(&before[graph[i].data[k]], i);
        if (open[i] == 0) safe[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        const Vec *list = &before[safe[head]];
        for (int k = 0; k < list->len; k++) {
            if (--open[list->data[k]] == 0) safe[tail++] = list->data[k];
        }
    }
    for (int i = 0; i < n; i++) {
        if (open[i] == 0) vec_push(&out, i);
        vec_free(&before[i]);
    }
    free(before);
    free(open);
    free(safe);
    return out;
}
//// v2
enum { NEW, OPEN, SAFE }; /* OPEN: on the current path, or known to be unsafe */

static bool is_safe(const Vec *graph, int u, char *color) {
    if (color[u] != NEW) return color[u] == SAFE;
    color[u] = OPEN;
    for (int k = 0; k < graph[u].len; k++) {
        if (!is_safe(graph, graph[u].data[k], color)) return false;
    }
    color[u] = SAFE;
    return true;
}

Vec eventual_safe_nodes(const Vec *graph, int n) {
    char *color = xcalloc((size_t)n, 1);
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (is_safe(graph, i, color)) vec_push(&out, i);
    }
    free(color);
    return out;
}
//// test
#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2), TO(2, 3), TO(5), TO(0), TO(5), {0}, {0}};
    CHECK_VEC("[2,4,5,6]", eventual_safe_nodes(one, 7));
    Vec two[] = {TO(1, 2, 3, 4), TO(1, 2), TO(3, 4), TO(0, 4), {0}};
    CHECK_VEC("[4]", eventual_safe_nodes(two, 5));
    Vec three[] = {TO(0)};
    CHECK_VEC("[]", eventual_safe_nodes(three, 1));
}
