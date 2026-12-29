#include "sell_colored_balls.h"

#include <stdlib.h>

#include "util.h"

#define MOD 1000000007LL

int max_profit(const int *inventory, int n, int orders) {
    int *sorted = copy_ints(inventory, n);
    sort_ints(sorted, n);
    long long total = 0, left = orders;
    for (int i = n - 1; left > 0; i--) {
        long long width = n - i, high = sorted[i], low = i > 0 ? sorted[i - 1] : 0;
        long long levels = lmin(high - low, left / width), bottom = high - levels;
        total = (total + (high + bottom + 1) * levels / 2 % MOD * width) % MOD;
        left -= levels * width;
        if (bottom > low) { /* not enough orders for another full level */
            total = (total + bottom * left) % MOD;
            left = 0;
        }
    }
    free(sorted);
    return (int)total;
}
