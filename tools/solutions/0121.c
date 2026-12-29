//// h
/* Returns the best profit from one purchase and one later sale, or 0. */
int max_profit(const int *prices, int n);
//// v1
int max_profit(const int *prices, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            best = imax(best, prices[j] - prices[i]);
        }
    }
    return best;
}
//// v2
int max_profit(const int *prices, int n) {
    int min_price = INT_MAX, best = 0;
    for (int i = 0; i < n; i++) {
        min_price = imin(min_price, prices[i]);
        best = imax(best, prices[i] - min_price);
    }
    return best;
}
//// test
TEST(example1) {
    CHECK_INT(5, max_profit(INTS(7, 1, 5, 3, 6, 4)));
}

TEST(decreasing_prices) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
}

TEST(single_day) {
    CHECK_INT(0, max_profit(INTS(3)));
}
