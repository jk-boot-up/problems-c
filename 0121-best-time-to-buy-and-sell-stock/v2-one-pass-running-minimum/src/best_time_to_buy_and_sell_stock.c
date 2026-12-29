#include "best_time_to_buy_and_sell_stock.h"

#include <limits.h>

#include "util.h"

int max_profit(const int *prices, int n) {
    int min_price = INT_MAX, best = 0;
    for (int i = 0; i < n; i++) {
        min_price = imin(min_price, prices[i]);
        best = imax(best, prices[i] - min_price);
    }
    return best;
}
