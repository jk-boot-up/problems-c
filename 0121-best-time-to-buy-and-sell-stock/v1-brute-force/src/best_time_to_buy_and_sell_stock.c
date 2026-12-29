#include "best_time_to_buy_and_sell_stock.h"

#include "util.h"

int max_profit(const int *prices, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            best = imax(best, prices[j] - prices[i]);
        }
    }
    return best;
}
