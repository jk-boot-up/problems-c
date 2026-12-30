#include "cheapest_flights.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k) {
    size_t bytes = (size_t)n * sizeof(int);
    int *cost = xmalloc(bytes), *next = xmalloc(bytes);
    for (int i = 0; i < n; i++) cost[i] = INT_MAX;
    cost[src] = 0;
    for (int round = 0; round <= k; round++) { /* every round allows one flight more */
        memcpy(next, cost, bytes);
        for (int i = 0; i < count; i++) {
            const int *f = flights[i];
            if (cost[f[0]] != INT_MAX) next[f[1]] = imin(next[f[1]], cost[f[0]] + f[2]);
        }
        memcpy(cost, next, bytes);
    }
    int result = cost[dst] == INT_MAX ? -1 : cost[dst];
    free(cost);
    free(next);
    return result;
}
