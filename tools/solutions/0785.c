//// h
/* graph[i] lists the neighbours of node i. Returns whether the n nodes can form two sides without a road inside a side. */
bool is_bipartite(const Vec *graph, int n);
//// v1
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

bool is_bipartite(const Vec *graph, int n) {
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    bool ok = true;
    for (int node = 0; node < n && ok; node++) {
        const Vec *next = &graph[node];
        for (int i = 0; i < next->len && ok; i++) {
            ok = find(parent, node) != find(parent, next->data[i]);
            parent[find(parent, next->data[i])] = find(parent, next->data[0]);
        }
    }
    free(parent);
    return ok;
}
//// v2
bool is_bipartite(const Vec *graph, int n) {
    int *color = xcalloc((size_t)n, sizeof *color); /* 0 = uncoloured, 1 / -1 = the two sides */
    int *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    bool ok = true;
    for (int s = 0; s < n && ok; s++) {
        if (color[s] != 0) continue;
        color[s] = 1;
        queue[tail++] = s;
        while (head < tail && ok) {
            int u = queue[head++];
            for (int i = 0; i < graph[u].len; i++) {
                int v = graph[u].data[i];
                if (color[v] == color[u]) ok = false;
                if (color[v] != 0) continue;
                color[v] = -color[u];
                queue[tail++] = v;
            }
        }
    }
    free(color);
    free(queue);
    return ok;
}
//// test
#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2, 3), TO(0, 2), TO(0, 1, 3), TO(0, 2)};
    CHECK(!is_bipartite(one, 4));
    Vec two[] = {TO(1, 3), TO(0, 2), TO(1, 3), TO(0, 2)};
    CHECK(is_bipartite(two, 4));
    Vec three[] = {{0}, TO(2), TO(1)};
    CHECK(is_bipartite(three, 3));
}
