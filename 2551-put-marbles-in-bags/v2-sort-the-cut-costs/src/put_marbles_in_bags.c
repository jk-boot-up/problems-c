#include "put_marbles_in_bags.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long put_marbles(const int *weights, int n, int k) {
    int cuts = n - 1;
    long long *cost = xmalloc((size_t)n * sizeof *cost), difference = 0;
    for (int i = 0; i < cuts; i++) cost[i] = (long long)weights[i] + weights[i + 1];
    qsort(cost, (size_t)cuts, sizeof *cost, cmp_ll);
    for (int i = 0; i < k - 1; i++) difference += cost[cuts - 1 - i] - cost[i];
    free(cost);
    return difference;
}
