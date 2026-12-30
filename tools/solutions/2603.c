//// h
/*
 * The n - 1 edges form a tree; coins[i] is 1 if node i has a coin. From any node, all coins at most two edges away can be
 * collected. Returns the fewest edges to walk (each time counts) from some node to collect all coins and come back.
 */
int collect_the_coins(const int *coins, int n, int (*edges)[2]);
//// v1
/* Returns the depth of the deepest coin below x (0 for x itself), or -1, and counts the edges that must be walked. */
static int deepest_coin(const Vec *graph, const int *coins, int x, int parent, int *walked) {
    int deepest = coins[x] == 1 ? 0 : -1;
    for (int i = 0; i < graph[x].len; i++) {
        int y = graph[x].data[i];
        if (y == parent) continue;
        int depth = deepest_coin(graph, coins, y, x, walked);
        *walked += depth >= 2;
        if (depth >= 0) deepest = imax(deepest, depth + 1);
    }
    return deepest;
}

int collect_the_coins(const int *coins, int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int best = INT_MAX;
    for (int root = 0; root < n; root++) {
        int walked = 0;
        deepest_coin(graph, coins, root, -1, &walked);
        best = imin(best, 2 * walked);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return best;
}
//// v2
int collect_the_coins(const int *coins, int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    int *degree = xcalloc((size_t)n, sizeof *degree), left = n - 1; /* left: number of edges */
    for (int i = 0; i < n - 1; i++) {
        int a = edges[i][0], b = edges[i][1];
        vec_push(&graph[a], b);
        vec_push(&graph[b], a);
        degree[a]++;
        degree[b]++;
    }
    int *leaves = xmalloc((size_t)n * sizeof *leaves), size = 0;
    for (int i = 0; i < n; i++) {
        if (degree[i] == 1 && coins[i] == 0) leaves[size++] = i;
    }
    for (int k = 0; k < size; k++) { /* branches without coins */
        int x = leaves[k];
        if (degree[x] == 0) continue;
        degree[x] = 0;
        left--;
        for (int i = 0; i < graph[x].len; i++) {
            int y = graph[x].data[i];
            if (degree[y] > 0 && --degree[y] == 1 && coins[y] == 0) leaves[size++] = y;
        }
    }
    for (int round = 0; round < 2; round++) { /* coins can be reached from two steps away */
        size = 0;
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) leaves[size++] = i;
        }
        for (int k = 0; k < size; k++) {
            int x = leaves[k];
            if (degree[x] == 0) continue;
            degree[x] = 0;
            left--;
            for (int i = 0; i < graph[x].len; i++) {
                int y = graph[x].data[i];
                if (degree[y] > 0) degree[y]--;
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(degree);
    free(leaves);
    return 2 * imax(0, left);
}
//// test
TEST(examples) {
    int line[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}};
    int tree[][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {5, 6}, {5, 7}};
    CHECK_INT(2, collect_the_coins(INTS(1, 0, 0, 0, 0, 1), line));
    CHECK_INT(2, collect_the_coins(INTS(0, 0, 0, 1, 1, 0, 0, 1), tree));
    CHECK_INT(0, collect_the_coins(INTS(0), NULL));
    CHECK_INT(0, collect_the_coins(INTS(1, 1, 1), line));
    CHECK_INT(0, collect_the_coins(INTS(0, 0, 0), line));
    CHECK_INT(4, collect_the_coins(INTS(1, 0, 0, 0, 0, 0, 1), line));
}
