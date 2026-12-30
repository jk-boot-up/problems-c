//// h
/*
 * days holds the n travel days in rising order; tickets for 1, 7 and 30 days in a row cost costs[0], costs[1] and costs[2].
 * Returns the lowest cost for all travel days.
 */
int mincost_tickets(const int *days, int n, const int costs[3]);
//// v1
static const int LENGTH[3] = {1, 7, 30};

int mincost_tickets(const int *days, int n, const int costs[3]) {
    if (n == 0) return 0;
    int best = INT_MAX;
    for (int k = 0; k < 3; k++) {
        int j = 0; /* number of days that the ticket covers */
        while (j < n && days[j] < days[0] + LENGTH[k]) j++;
        best = imin(best, costs[k] + mincost_tickets(days + j, n - j, costs));
    }
    return best;
}
//// v2
static const int LENGTH[3] = {1, 7, 30};

int mincost_tickets(const int *days, int n, const int costs[3]) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp), from[3] = {0}; /* from: the first day each ticket covers */
    for (int i = 1; i <= n; i++) {
        dp[i] = INT_MAX;
        for (int k = 0; k < 3; k++) {
            while (days[from[k]] <= days[i - 1] - LENGTH[k]) from[k]++;
            dp[i] = imin(dp[i], dp[from[k]] + costs[k]);
        }
    }
    int cost = dp[n];
    free(dp);
    return cost;
}
//// test
TEST(examples) {
    CHECK_INT(11, mincost_tickets(INTS(1, 4, 6, 7, 8, 20), (const int[]){2, 7, 15}));
    CHECK_INT(17, mincost_tickets(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 30, 31), (const int[]){2, 7, 15}));
    CHECK_INT(2, mincost_tickets(INTS(5), (const int[]){2, 7, 15}));
    CHECK_INT(2, mincost_tickets(INTS(1, 2, 3, 300), (const int[]){9, 2, 1}));
}
