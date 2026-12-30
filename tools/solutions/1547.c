//// h
/*
 * A stick of length n is cut at the count places in cuts, in any order; each cut costs the length of the piece that is cut.
 * Returns the lowest total cost.
 */
int min_cost(int n, const int *cuts, int count);
//// v1
static int cut(int from, int to, const int *cuts, int count) {
    int best = INT_MAX;
    for (int i = 0; i < count; i++) {
        int at = cuts[i];
        if (from < at && at < to) best = imin(best, cut(from, at, cuts, count) + cut(at, to, cuts, count));
    }
    return best == INT_MAX ? 0 : best + to - from;
}

int min_cost(int n, const int *cuts, int count) { return cut(0, n, cuts, count); }
//// v2
int min_cost(int n, const int *cuts, int count) {
    int m = count + 2, *at = xmalloc((size_t)m * sizeof *at); /* the cuts and both ends */
    memcpy(at, cuts, (size_t)count * sizeof *at);
    at[m - 2] = 0;
    at[m - 1] = n;
    sort_ints(at, m);
    int (*cost)[m] = xcalloc((size_t)m, sizeof *cost); /* cost[i][j]: for the piece from at[i] to at[j] */
    for (int width = 2; width < m; width++) {
        for (int i = 0; i + width < m; i++) {
            int j = i + width;
            cost[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++) cost[i][j] = imin(cost[i][j], cost[i][k] + cost[k][j] + at[j] - at[i]);
        }
    }
    int result = cost[0][m - 1];
    free(at);
    free(cost);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(16, min_cost(7, INTS(1, 3, 4, 5)));
    CHECK_INT(22, min_cost(9, INTS(5, 6, 1, 4, 2)));
    CHECK_INT(2, min_cost(2, INTS(1)));
}
