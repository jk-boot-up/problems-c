//// h
/* Returns the largest profit from any number of trades, each of which costs the fee. */
int max_profit(const int *prices, int n, int fee);
//// v1
int max_profit(const int *prices, int n, int fee) {
    int *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i] = most profit in the first i days */
    for (int i = 1; i <= n; i++) {
        best[i] = best[i - 1];
        for (int j = 0; j < i; j++) best[i] = imax(best[i], best[j] + prices[i - 1] - prices[j] - fee);
    }
    int result = best[n];
    free(best);
    return result;
}
//// v2
int max_profit(const int *prices, int n, int fee) {
    int cash = 0, hold = -prices[0];
    for (int i = 0; i < n; i++) {
        cash = imax(cash, hold + prices[i] - fee);
        hold = imax(hold, cash - prices[i]);
    }
    return cash;
}
//// test
TEST(examples) {
    CHECK_INT(8, max_profit(INTS(1, 3, 2, 8, 4, 9), 2));
    CHECK_INT(6, max_profit(INTS(1, 3, 7, 5, 10, 3), 3));
}
