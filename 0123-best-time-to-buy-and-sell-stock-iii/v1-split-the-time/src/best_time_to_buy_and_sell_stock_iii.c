#include "best_time_to_buy_and_sell_stock_iii.h"

#include "util.h"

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
