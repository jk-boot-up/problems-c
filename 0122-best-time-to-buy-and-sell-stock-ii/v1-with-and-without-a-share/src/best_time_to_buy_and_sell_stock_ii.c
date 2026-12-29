#include "best_time_to_buy_and_sell_stock_ii.h"

#include "util.h"

int max_profit(const int *prices, int n) {
    int cash = 0, share = -prices[0];
    for (int i = 0; i < n; i++) {
        cash = imax(cash, share + prices[i]);
        share = imax(share, cash - prices[i]);
    }
    return cash;
}
