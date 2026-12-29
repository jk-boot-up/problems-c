#include "stock_with_cooldown.h"

#include <limits.h>

#include "util.h"

int max_profit(const int *prices, int n) {
    int hold = INT_MIN, sold = 0, rest = 0; /* most money in each state */
    for (int i = 0; i < n; i++) {
        int prev_sold = sold;
        sold = hold + prices[i];
        hold = imax(hold, rest - prices[i]);
        rest = imax(rest, prev_sold);
    }
    return imax(sold, rest);
}
