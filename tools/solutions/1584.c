//// h
/* Joining two points costs |x1 - x2| + |y1 - y2|. Returns the lowest cost of joining all of them. */
int min_cost_connect_points(int (*points)[2], int n);
//// v1
typedef struct {
    int cost;
    int a, b; /* indices of the two points */
} Pair;

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int min_cost_connect_points(int (*points)[2], int n) {
    int count = 0, total = 0;
    Pair *pairs = xmalloc((size_t)n * (size_t)n / 2 * sizeof *pairs);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            pairs[count++] = (Pair){abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]), i, j};
        }
    }
    qsort(pairs, (size_t)count, sizeof *pairs, cmp_first);
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) {
        int a = find(parent, pairs[i].a), b = find(parent, pairs[i].b);
        if (a == b) continue; /* they are joined already */
        parent[a] = b;
        total += pairs[i].cost;
    }
    free(pairs);
    free(parent);
    return total;
}
//// v2
int min_cost_connect_points(int (*points)[2], int n) {
    int total = 0;
    int *best = xmalloc((size_t)n * sizeof *best); /* lowest cost of joining a point to the tree */
    bool *in_tree = xcalloc((size_t)n, sizeof *in_tree);
    for (int i = 0; i < n; i++) best[i] = INT_MAX;
    best[0] = 0;
    for (int round = 0; round < n; round++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!in_tree[i] && (u < 0 || best[i] < best[u])) u = i;
        }
        in_tree[u] = true;
        total += best[u];
        for (int v = 0; v < n; v++) {
            if (in_tree[v]) continue;
            best[v] = imin(best[v], abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]));
        }
    }
    free(best);
    free(in_tree);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(20, min_cost_connect_points(ROWS(2, {0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0})));
    CHECK_INT(18, min_cost_connect_points(ROWS(2, {3, 12}, {-2, 5}, {-4, 1})));
    CHECK_INT(0, min_cost_connect_points(ROWS(2, {0, 0})));
}
