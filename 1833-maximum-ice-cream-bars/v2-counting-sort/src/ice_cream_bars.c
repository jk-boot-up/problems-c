#include "ice_cream_bars.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_ice_cream(const int *costs, int n, int coins) {
    int highest = 0, bars = 0;
    for (int i = 0; i < n; i++) highest = imax(highest, costs[i]);
    int *count = xcalloc((size_t)highest + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[costs[i]]++;
    for (int price = 1; price <= highest && price <= coins; price++) {
        int buy = imin(count[price], coins / price);
        bars += buy;
        coins -= buy * price;
    }
    free(count);
    return bars;
}
