#include "best_time_to_buy_and_sell_stock_iii.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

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
