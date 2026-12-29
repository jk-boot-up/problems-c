#include "min_cost_for_tickets.h"

#include <limits.h>

#include "util.h"

static const int LENGTH[3] = {1, 7, 30};

int mincost_tickets(const int *days, int n, const int costs[3]) {
    if (n == 0) return 0;
    int best = INT_MAX;
    for (int k = 0; k < 3; k++) {
        int j = 0; /* number of days that the ticket covers */
        while (j < n && days[j] < days[0] + LENGTH[k]) j++;
        best = imin(best, costs[k] + mincost_tickets(days + j, n - j, costs));
    }
    return best;
}
