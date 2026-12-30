#include "min_cost_connect_points.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_cost_connect_points(int (*points)[2], int n) {
    int total = 0;
    int *best = xmalloc((size_t)n * sizeof *best); /* lowest cost of joining a point to the tree */
    bool *in_tree = xcalloc((size_t)n, sizeof *in_tree);
    for (int i = 0; i < n; i++) best[i] = INT_MAX;
    best[0] = 0;
    for (int round = 0; round < n; round++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!in_tree[i] && (u < 0 || best[i] < best[u])) u = i;
        }
        in_tree[u] = true;
        total += best[u];
        for (int v = 0; v < n; v++) {
            if (in_tree[v]) continue;
            best[v] = imin(best[v], abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]));
        }
    }
    free(best);
    free(in_tree);
    return total;
}
