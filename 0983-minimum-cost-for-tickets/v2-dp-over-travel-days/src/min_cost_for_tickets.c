#include "min_cost_for_tickets.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int LENGTH[3] = {1, 7, 30};

int mincost_tickets(const int *days, int n, const int costs[3]) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp), from[3] = {0}; /* from: the first day each ticket covers */
    for (int i = 1; i <= n; i++) {
        dp[i] = INT_MAX;
        for (int k = 0; k < 3; k++) {
            while (days[from[k]] <= days[i - 1] - LENGTH[k]) from[k]++;
            dp[i] = imin(dp[i], dp[from[k]] + costs[k]);
        }
    }
    int cost = dp[n];
    free(dp);
    return cost;
}
