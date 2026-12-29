#include "ice_cream_bars.h"

#include <stdlib.h>

#include "util.h"

int max_ice_cream(const int *costs, int n, int coins) {
    int *sorted = copy_ints(costs, n), bars = 0;
    sort_ints(sorted, n);
    while (bars < n && sorted[bars] <= coins) coins -= sorted[bars++];
    free(sorted);
    return bars;
}
