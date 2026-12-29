//// h
/* Returns the best total profit from any number of trades, holding at most one share at a time. */
int max_profit(const int *prices, int n);
//// v1
int max_profit(const int *prices, int n) {
    int cash = 0, share = -prices[0];
    for (int i = 0; i < n; i++) {
        cash = imax(cash, share + prices[i]);
        share = imax(share, cash - prices[i]);
    }
    return cash;
}
//// v2
int max_profit(const int *prices, int n) {
    int profit = 0;
    for (int i = 1; i < n; i++) {
        profit += imax(0, prices[i] - prices[i - 1]);
    }
    return profit;
}
//// test
TEST(example1) {
    CHECK_INT(7, max_profit(INTS(7, 1, 5, 3, 6, 4)));
}

TEST(increasing) {
    CHECK_INT(4, max_profit(INTS(1, 2, 3, 4, 5)));
}

TEST(decreasing) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
}
