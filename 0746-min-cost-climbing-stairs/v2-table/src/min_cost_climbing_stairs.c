#include "min_cost_climbing_stairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_cost_climbing_stairs(const int *cost, int n) {
    int *reach = xcalloc((size_t)n + 1, sizeof *reach); /* reach[i] = lowest price of standing on step i */
    for (int i = 2; i <= n; i++) {
        reach[i] = imin(reach[i - 1] + cost[i - 1], reach[i - 2] + cost[i - 2]);
    }
    int result = reach[n];
    free(reach);
    return result;
}
