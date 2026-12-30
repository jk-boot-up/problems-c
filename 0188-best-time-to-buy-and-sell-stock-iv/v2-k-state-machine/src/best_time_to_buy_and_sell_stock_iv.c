#include "best_time_to_buy_and_sell_stock_iv.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_profit(int k, const int *prices, int n) {
    if (k >= n / 2) { /* the limit does not matter: take every rise */
        int profit = 0;
        for (int i = 1; i < n; i++) profit += imax(0, prices[i] - prices[i - 1]);
        return profit;
    }
    int *buy = xmalloc((size_t)(k + 1) * sizeof *buy), *sell = xcalloc((size_t)k + 1, sizeof *sell);
    for (int t = 0; t <= k; t++) buy[t] = INT_MIN;
    for (int i = 0; i < n; i++) {
        for (int t = 1; t <= k; t++) {
            buy[t] = imax(buy[t], sell[t - 1] - prices[i]);
            sell[t] = imax(sell[t], buy[t] + prices[i]);
        }
    }
    int result = sell[k];
    free(buy);
    free(sell);
    return result;
}
