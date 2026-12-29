#include "polygon_triangulation.h"

#include <limits.h>

#include "util.h"

/* Returns the lowest cost for the part with the corners i to j. */
static int cost(const int *v, int i, int j) {
    if (j - i < 2) return 0;
    int best = INT_MAX;
    for (int k = i + 1; k < j; k++) best = imin(best, cost(v, i, k) + cost(v, k, j) + v[i] * v[k] * v[j]);
    return best;
}

int min_score_triangulation(const int *values, int n) { return cost(values, 0, n - 1); }
