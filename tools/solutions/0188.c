//// h
/* Returns the largest profit from at most k trades that do not overlap. */
int max_profit(int k, const int *prices, int n);
//// v1
int max_profit(int k, const int *prices, int n) {
    if (n == 0) return 0;
    int trades = imin(k, n / 2);
    int (*best)[n] = xcalloc((size_t)trades + 1, sizeof *best); /* best[t][day] = most money with t trades */
    for (int t = 1; t <= trades; t++) {
        int bought = -prices[0];
        for (int day = 1; day < n; day++) {
            best[t][day] = imax(best[t][day - 1], bought + prices[day]);
            bought = imax(bought, best[t - 1][day] - prices[day]);
        }
    }
    int result = best[trades][n - 1];
    free(best);
    return result;
}
//// v2
int max_profit(int k, const int *prices, int n) {
    if (k >= n / 2) { /* the limit does not matter: take every rise */
        int profit = 0;
        for (int i = 1; i < n; i++) profit += imax(0, prices[i] - prices[i - 1]);
        return profit;
    }
    int *buy = xmalloc((size_t)(k + 1) * sizeof *buy), *sell = xcalloc((size_t)k + 1, sizeof *sell);
    for (int t = 0; t <= k; t++) buy[t] = INT_MIN;
    for (int i = 0; i < n; i++) {
        for (int t = 1; t <= k; t++) {
            buy[t] = imax(buy[t], sell[t - 1] - prices[i]);
            sell[t] = imax(sell[t], buy[t] + prices[i]);
        }
    }
    int result = sell[k];
    free(buy);
    free(sell);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_profit(2, INTS(2, 4, 1)));
    CHECK_INT(7, max_profit(2, INTS(3, 2, 6, 5, 0, 3)));
}

TEST(limit_binds) {
    CHECK_INT(6, max_profit(1, INTS(1, 3, 1, 7)));
    CHECK_INT(8, max_profit(2, INTS(1, 3, 1, 7)));
}

TEST(large_k) {
    CHECK_INT(8, max_profit(100, INTS(1, 3, 1, 7)));
}
