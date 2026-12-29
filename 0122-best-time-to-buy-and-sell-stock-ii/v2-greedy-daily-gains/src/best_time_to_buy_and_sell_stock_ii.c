#include "best_time_to_buy_and_sell_stock_ii.h"

#include "util.h"

int max_profit(const int *prices, int n) {
    int profit = 0;
    for (int i = 1; i < n; i++) {
        profit += imax(0, prices[i] - prices[i - 1]);
    }
    return profit;
}
