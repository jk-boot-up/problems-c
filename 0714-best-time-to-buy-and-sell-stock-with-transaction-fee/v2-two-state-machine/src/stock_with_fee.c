#include "stock_with_fee.h"

#include "util.h"

int max_profit(const int *prices, int n, int fee) {
    int cash = 0, hold = -prices[0];
    for (int i = 0; i < n; i++) {
        cash = imax(cash, hold + prices[i] - fee);
        hold = imax(hold, cash - prices[i]);
    }
    return cash;
}
