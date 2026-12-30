//// h
/*
 * A move merges exactly k neighbouring piles into one and costs the number of their stones. Returns the lowest total cost to
 * get a single pile, or -1.
 */
int merge_stones(const int *stones, int n, int k);
//// v1
enum { NONE = 1000000 };

/* Returns the lowest cost to turn the piles i to j into m piles, or NONE; memo holds known results, otherwise -1. */
static int piles(const int *prefix, int n, int k, int memo[n][n][k + 1], int i, int j, int m) {
    if (i == j) return m == 1 ? 0 : NONE;
    if (m > j - i + 1) return NONE;
    if (memo[i][j][m] >= 0) return memo[i][j][m];
    int best = NONE;
    if (m == 1) best = imin(NONE, piles(prefix, n, k, memo, i, j, k) + prefix[j + 1] - prefix[i]);
    for (int mid = i; m > 1 && mid < j; mid += k - 1) {
        best = imin(best, piles(prefix, n, k, memo, i, mid, 1) + piles(prefix, n, k, memo, mid + 1, j, m - 1));
    }
    return memo[i][j][m] = best;
}

int merge_stones(const int *stones, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), (*memo)[n][k + 1] = xmalloc((size_t)n * sizeof *memo);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];
    memset(memo, -1, (size_t)n * sizeof *memo);
    int cost = piles(prefix, n, k, memo, 0, n - 1, 1);
    free(prefix);
    free(memo);
    return cost >= NONE ? -1 : cost;
}
//// v2
int merge_stones(const int *stones, int n, int k) {
    if ((n - 1) % (k - 1) != 0) return -1;
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), (*cost)[n] = xcalloc((size_t)n, sizeof *cost);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];
    for (int width = k - 1; width < n; width++) {
        for (int i = 0; i + width < n; i++) {
            int j = i + width;
            cost[i][j] = INT_MAX;
            for (int mid = i; mid < j; mid += k - 1) cost[i][j] = imin(cost[i][j], cost[i][mid] + cost[mid + 1][j]);
            if (width % (k - 1) == 0) cost[i][j] += prefix[j + 1] - prefix[i];
        }
    }
    int result = cost[0][n - 1];
    free(prefix);
    free(cost);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(20, merge_stones(INTS(3, 2, 4, 1), 2));
    CHECK_INT(-1, merge_stones(INTS(3, 2, 4, 1), 3));
    CHECK_INT(25, merge_stones(INTS(3, 5, 1, 2, 6), 3));
    CHECK_INT(0, merge_stones(INTS(7), 5));
}
