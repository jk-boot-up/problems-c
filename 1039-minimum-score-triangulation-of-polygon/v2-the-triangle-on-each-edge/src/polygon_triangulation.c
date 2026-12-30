#include "polygon_triangulation.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_score_triangulation(const int *values, int n) {
    int (*cost)[n] = xcalloc((size_t)n, sizeof *cost); /* cost[i][j]: for the part with the corners i to j */
    for (int i = n - 3; i >= 0; i--) {
        for (int j = i + 2; j < n; j++) {
            cost[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++) {
                cost[i][j] = imin(cost[i][j], cost[i][k] + cost[k][j] + values[i] * values[k] * values[j]);
            }
        }
    }
    int result = cost[0][n - 1];
    free(cost);
    return result;
}
