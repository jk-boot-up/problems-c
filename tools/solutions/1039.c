//// h
/*
 * A convex polygon with n >= 3 corners is cut into triangles; each one costs the product of the values at its corners.
 * Returns the lowest total cost.
 */
int min_score_triangulation(const int *values, int n);
//// v1
/* Returns the lowest cost for the part with the corners i to j. */
static int cost(const int *v, int i, int j) {
    if (j - i < 2) return 0;
    int best = INT_MAX;
    for (int k = i + 1; k < j; k++) best = imin(best, cost(v, i, k) + cost(v, k, j) + v[i] * v[k] * v[j]);
    return best;
}

int min_score_triangulation(const int *values, int n) { return cost(values, 0, n - 1); }
//// v2
int min_score_triangulation(const int *values, int n) {
    int (*cost)[n] = xcalloc((size_t)n, sizeof *cost); /* cost[i][j]: for the part with the corners i to j */
    for (int i = n - 3; i >= 0; i--) {
        for (int j = i + 2; j < n; j++) {
            cost[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++) {
                cost[i][j] = imin(cost[i][j], cost[i][k] + cost[k][j] + values[i] * values[k] * values[j]);
            }
        }
    }
    int result = cost[0][n - 1];
    free(cost);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, min_score_triangulation(INTS(1, 2, 3)));
    CHECK_INT(144, min_score_triangulation(INTS(3, 7, 4, 5)));
    CHECK_INT(13, min_score_triangulation(INTS(1, 3, 1, 4, 1, 5)));
}
