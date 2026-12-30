//// h
/* Returns the number of different search trees with the values 1 to n (n <= 19). */
int num_trees(int n);
//// v1
int num_trees(int n) {
    if (n <= 1) return 1;
    int count = 0;
    for (int root = 1; root <= n; root++) count += num_trees(root - 1) * num_trees(n - root);
    return count;
}
//// v2
int num_trees(int n) {
    int *g = xcalloc((size_t)n + 1, sizeof *g);
    g[0] = 1;
    for (int k = 1; k <= n; k++) {
        for (int root = 1; root <= k; root++) g[k] += g[root - 1] * g[k - root];
    }
    int result = g[n];
    free(g);
    return result;
}
//// v3
int num_trees(int n) {
    long long catalan = 1;
    for (int k = 0; k < n; k++) catalan = catalan * 2 * (2 * k + 1) / (k + 2);
    return (int)catalan;
}
//// test
TEST(counts) {
    CHECK_INT(1, num_trees(1));
    CHECK_INT(2, num_trees(2));
    CHECK_INT(5, num_trees(3));
    CHECK_INT(14, num_trees(4));
    CHECK_INT(1767263190, num_trees(19));
}
