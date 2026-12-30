//// h
/*
 * graph[i][j] is 1 if nodes i and j are linked. The malware spreads from the k initial nodes to everything they reach.
 * Returns the initial node whose removal from the list leaves the fewest infected nodes, of several the smallest one.
 */
int min_malware_spread(int n, int graph[n][n], const int *initial, int k);
//// v1
/* Infects everything that x reaches and returns the number of new nodes. */
static int spread(int n, int graph[n][n], int x, bool *sick) {
    if (sick[x]) return 0;
    sick[x] = true;
    int count = 1;
    for (int y = 0; y < n; y++) {
        if (graph[x][y] == 1) count += spread(n, graph, y, sick);
    }
    return count;
}

int min_malware_spread(int n, int graph[n][n], const int *initial, int k) {
    int *nodes = copy_ints(initial, k), best = -1, fewest = INT_MAX;
    bool *sick = xmalloc((size_t)n * sizeof *sick);
    sort_ints(nodes, k);
    for (int removed = 0; removed < k; removed++) {
        memset(sick, 0, (size_t)n * sizeof *sick);
        int count = 0;
        for (int i = 0; i < k; i++) {
            if (i != removed) count += spread(n, graph, nodes[i], sick);
        }
        if (count < fewest) {
            fewest = count;
            best = nodes[removed];
        }
    }
    free(nodes);
    free(sick);
    return best;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int min_malware_spread(int n, int graph[n][n], const int *initial, int k) {
    int *parent = xmalloc((size_t)n * sizeof *parent), best = -1, saved = -1;
    int *size = xcalloc((size_t)n, sizeof *size), *infected = xcalloc((size_t)n, sizeof *infected); /* by the root */
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (graph[i][j] == 1) parent[find(parent, i)] = find(parent, j);
        }
    }
    for (int i = 0; i < n; i++) size[find(parent, i)]++;
    for (int i = 0; i < k; i++) infected[find(parent, initial[i])]++;
    for (int i = 0; i < k; i++) {
        int x = initial[i], root = find(parent, x), s = infected[root] == 1 ? size[root] : 0;
        if (s < saved || (s == saved && x > best)) continue;
        saved = s;
        best = x;
    }
    free(parent);
    free(size);
    free(infected);
    return best;
}
//// test
TEST(examples) {
    int a[][3] = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}, b[][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    int c[][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, d[][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 1}};
    CHECK_INT(0, min_malware_spread(3, a, INTS(0, 1)));
    CHECK_INT(0, min_malware_spread(3, b, INTS(0, 2)));
    CHECK_INT(1, min_malware_spread(3, c, INTS(1, 2)));
    CHECK_INT(2, min_malware_spread(4, d, INTS(0, 2)));
}
