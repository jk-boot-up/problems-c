#include "min_cost_in_time.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n) {
    const int none = 1000000000;
    int (*cost)[n] = xmalloc(((size_t)max_time + 1) * sizeof *cost), best = none; /* cost[t][i]: at city i after t minutes */
    for (int t = 0; t <= max_time; t++) {
        for (int i = 0; i < n; i++) cost[t][i] = none;
    }
    cost[0][0] = fees[0];
    for (int t = 1; t <= max_time; t++) {
        for (int e = 0; e < m; e++) {
            int a = edges[e][0], b = edges[e][1], minutes = edges[e][2];
            if (minutes > t) continue;
            cost[t][b] = imin(cost[t][b], cost[t - minutes][a] + fees[b]);
            cost[t][a] = imin(cost[t][a], cost[t - minutes][b] + fees[a]);
        }
        best = imin(best, cost[t][n - 1]);
    }
    free(cost);
    return best >= none ? -1 : best;
}
