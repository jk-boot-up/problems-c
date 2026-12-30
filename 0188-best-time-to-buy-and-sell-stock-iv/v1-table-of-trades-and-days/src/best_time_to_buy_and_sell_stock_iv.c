#include "best_time_to_buy_and_sell_stock_iv.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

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
