#include "minimum_cost_walk.h"

#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out) {
    int *parent = xmalloc((size_t)n * sizeof *parent), *cost = xmalloc((size_t)n * sizeof *cost);
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        cost[i] = -1; /* all bits set */
    }
    for (int e = 0; e < m; e++) {
        int a = find(parent, edges[e][0]), b = find(parent, edges[e][1]);
        parent[a] = b;
        cost[b] &= cost[a] & edges[e][2];
    }
    for (int i = 0; i < count; i++) {
        int a = find(parent, query[i][0]);
        out[i] = a == find(parent, query[i][1]) ? cost[a] : -1;
    }
    free(parent);
    free(cost);
}
