#include "best_time_to_buy_and_sell_stock_iii.h"

#include <limits.h>

#include "util.h"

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
