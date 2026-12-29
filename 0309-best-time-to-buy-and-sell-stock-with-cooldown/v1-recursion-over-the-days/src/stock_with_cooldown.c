#include "stock_with_cooldown.h"

#include <stdbool.h>

#include "util.h"

static int best(const int *prices, int n, int day, bool share) {
    if (day >= n) return 0;
    int wait = best(prices, n, day + 1, share);
    int trade = share ? prices[day] + best(prices, n, day + 2, false) : -prices[day] + best(prices, n, day + 1, true);
    return imax(wait, trade);
}

int max_profit(const int *prices, int n) {
    return best(prices, n, 0, false);
}
