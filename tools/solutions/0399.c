//// h
/*
 * equations[i] = {a, b} means a / b = values[i]. Returns the value of every query {c, d}, which is c / d, or -1 if it is
 * unknown. The caller frees the array.
 */
double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q);
//// v1
/* Variables are numbered; parent and weight describe the union-find forest, with weight[x] = x / parent[x]. */
typedef struct {
    StrMap ids;
    int *parent;
    double *weight;
} Forest;

static int add(Forest *f, const char *name) {
    int id = (int)smap_get(&f->ids, name, -1);
    if (id < 0) {
        id = f->ids.map.size;
        smap_put(&f->ids, name, id);
        f->parent[id] = id;
        f->weight[id] = 1.0;
    }
    return id;
}

static int find(Forest *f, int x) {
    int p = f->parent[x];
    if (p != x) {
        int root = find(f, p);
        f->weight[x] *= f->weight[p];
        f->parent[x] = root;
    }
    return f->parent[x];
}

double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q) {
    Forest f = {{{0}}, xmalloc((size_t)(2 * n) * sizeof(int)), xmalloc((size_t)(2 * n) * sizeof(double))};
    for (int i = 0; i < n; i++) {
        int a = add(&f, equations[i][0]), b = add(&f, equations[i][1]), ra = find(&f, a), rb = find(&f, b);
        if (ra != rb) {
            f.parent[ra] = rb;
            f.weight[ra] = values[i] * f.weight[b] / f.weight[a];
        }
    }
    double *out = xmalloc((size_t)q * sizeof *out);
    for (int i = 0; i < q; i++) {
        int c = (int)smap_get(&f.ids, queries[i][0], -1), d = (int)smap_get(&f.ids, queries[i][1], -1);
        out[i] = c < 0 || d < 0 || find(&f, c) != find(&f, d) ? -1.0 : f.weight[c] / f.weight[d];
    }
    smap_free(&f.ids);
    free(f.parent);
    free(f.weight);
    return out;
}
//// v2
/* An edge a -> b with a / b = ratio; the edges that leave one variable form a linked list. */
typedef struct {
    int to;
    double ratio;
    int next; /* index of the next edge, or -1 */
} Edge;

static int add(StrMap *ids, int *first, const char *name) {
    int id = (int)smap_get(ids, name, -1);
    if (id < 0) {
        id = ids->map.size;
        smap_put(ids, name, id);
        first[id] = -1;
    }
    return id;
}

static double dfs(const Edge *edges, const int *first, int cur, int target, bool *seen) {
    if (cur == target) return 1.0;
    seen[cur] = true;
    for (int e = first[cur]; e >= 0; e = edges[e].next) {
        if (seen[edges[e].to]) continue;
        double rest = dfs(edges, first, edges[e].to, target, seen);
        if (rest >= 0) return edges[e].ratio * rest;
    }
    return -1.0;
}

double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q) {
    StrMap ids = {0};
    int *first = xmalloc((size_t)(2 * n) * sizeof *first);
    Edge *edges = xmalloc((size_t)(2 * n) * sizeof *edges);
    for (int i = 0; i < n; i++) {
        int a = add(&ids, first, equations[i][0]), b = add(&ids, first, equations[i][1]);
        edges[2 * i] = (Edge){b, values[i], first[a]};
        first[a] = 2 * i;
        edges[2 * i + 1] = (Edge){a, 1.0 / values[i], first[b]};
        first[b] = 2 * i + 1;
    }
    double *out = xmalloc((size_t)q * sizeof *out);
    for (int i = 0; i < q; i++) {
        int c = (int)smap_get(&ids, queries[i][0], -1), d = (int)smap_get(&ids, queries[i][1], -1);
        bool *seen = xcalloc((size_t)(2 * n), sizeof *seen);
        out[i] = c < 0 || d < 0 ? -1.0 : dfs(edges, first, c, d, seen);
        free(seen);
    }
    smap_free(&ids);
    free(first);
    free(edges);
    return out;
}
//// test
TEST(example) {
    char *equations[][2] = {{"a", "b"}, {"b", "c"}}, *queries[][2] = {{"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"}};
    double *out = calc_equation(equations, (double[]){2.0, 3.0}, 2, queries, 5);
    CHECK_NEAR(6.0, out[0]);
    CHECK_NEAR(0.5, out[1]);
    CHECK_NEAR(-1.0, out[2]);
    CHECK_NEAR(1.0, out[3]);
    CHECK_NEAR(-1.0, out[4]);
    free(out);
}

TEST(disconnected_components) {
    char *equations[][2] = {{"a", "b"}, {"c", "d"}}, *queries[][2] = {{"a", "d"}, {"d", "c"}};
    double *out = calc_equation(equations, (double[]){1.5, 2.5}, 2, queries, 2);
    CHECK_NEAR(-1.0, out[0]);
    CHECK_NEAR(0.4, out[1]);
    free(out);
}
