//// h
/* Returns the largest profit from at most two trades that do not overlap. */
int max_profit(const int *prices, int n);
//// v1
/* Best profit of one trade between two days. */
static int single(const int *prices, int from, int to) {
    int lowest = prices[from], profit = 0;
    for (int i = from; i <= to; i++) {
        lowest = imin(lowest, prices[i]);
        profit = imax(profit, prices[i] - lowest);
    }
    return profit;
}

int max_profit(const int *prices, int n) {
    int best = 0;
    for (int split = 0; split < n; split++) {
        best = imax(best, single(prices, 0, split) + single(prices, split, n - 1));
    }
    return best;
}
//// v2
int max_profit(const int *prices, int n) {
    int *before = xcalloc((size_t)n, sizeof *before); /* before[i] = best trade up to day i */
    int lowest = prices[0];
    for (int i = 1; i < n; i++) {
        lowest = imin(lowest, prices[i]);
        before[i] = imax(before[i - 1], prices[i] - lowest);
    }
    int highest = 0, after = 0, best = 0;
    for (int i = n - 1; i >= 0; i--) {
        highest = imax(highest, prices[i]);
        after = imax(after, highest - prices[i]);
        best = imax(best, before[i] + after);
    }
    free(before);
    return best;
}
//// v3
int max_profit(const int *prices, int n) {
    int buy1 = INT_MIN, sell1 = 0, buy2 = INT_MIN, sell2 = 0; /* most money after each step */
    for (int i = 0; i < n; i++) {
        int p = prices[i];
        buy1 = imax(buy1, -p);
        sell1 = imax(sell1, buy1 + p);
        buy2 = imax(buy2, sell1 - p);
        sell2 = imax(sell2, buy2 + p);
    }
    return sell2;
}
//// test
TEST(two_trades) {
    CHECK_INT(6, max_profit(INTS(3, 3, 5, 0, 0, 3, 1, 4)));
}

TEST(one_trade_enough) {
    CHECK_INT(4, max_profit(INTS(1, 2, 3, 4, 5)));
}

TEST(none) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
    CHECK_INT(0, max_profit(INTS(1)));
}
