//// h
/* Returns the largest profit from any number of trades, with at least one free day after every sale. */
int max_profit(const int *prices, int n);
//// v1
static int best(const int *prices, int n, int day, bool share) {
    if (day >= n) return 0;
    int wait = best(prices, n, day + 1, share);
    int trade = share ? prices[day] + best(prices, n, day + 2, false) : -prices[day] + best(prices, n, day + 1, true);
    return imax(wait, trade);
}

int max_profit(const int *prices, int n) {
    return best(prices, n, 0, false);
}
//// v2
int max_profit(const int *prices, int n) {
    int hold = INT_MIN, sold = 0, rest = 0; /* most money in each state */
    for (int i = 0; i < n; i++) {
        int prev_sold = sold;
        sold = hold + prices[i];
        hold = imax(hold, rest - prices[i]);
        rest = imax(rest, prev_sold);
    }
    return imax(sold, rest);
}
//// test
TEST(examples) {
    CHECK_INT(3, max_profit(INTS(1, 2, 3, 0, 2)));
    CHECK_INT(0, max_profit(INTS(1)));
    CHECK_INT(3, max_profit(INTS(2, 1, 4)));
}
