#include "min_cost_to_cut_stick.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_cost(int n, const int *cuts, int count) {
    int m = count + 2, *at = xmalloc((size_t)m * sizeof *at); /* the cuts and both ends */
    memcpy(at, cuts, (size_t)count * sizeof *at);
    at[m - 2] = 0;
    at[m - 1] = n;
    sort_ints(at, m);
    int (*cost)[m] = xcalloc((size_t)m, sizeof *cost); /* cost[i][j]: for the piece from at[i] to at[j] */
    for (int width = 2; width < m; width++) {
        for (int i = 0; i + width < m; i++) {
            int j = i + width;
            cost[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++) cost[i][j] = imin(cost[i][j], cost[i][k] + cost[k][j] + at[j] - at[i]);
        }
    }
    int result = cost[0][m - 1];
    free(at);
    free(cost);
    return result;
}
