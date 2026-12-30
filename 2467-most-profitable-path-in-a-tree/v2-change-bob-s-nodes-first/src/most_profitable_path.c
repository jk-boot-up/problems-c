#include "most_profitable_path.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *parent = xmalloc((size_t)n * sizeof *parent), *depth = xcalloc((size_t)n, sizeof *depth);
    int *order = xcalloc((size_t)n, sizeof *order), *income = copy_ints(amount, n); /* order: from the root down */
    parent[0] = -1;
    for (int i = 0, found = 1; i < n; i++) {
        int node = order[i];
        for (int k = 0; k < near[node].len; k++) {
            int to = near[node].data[k];
            if (to == parent[node]) continue;
            parent[to] = node;
            depth[to] = depth[node] + 1;
            order[found++] = to;
        }
    }
    for (int node = bob, time = 0; node >= 0 && time <= depth[node]; node = parent[node], time++) {
        income[node] = time < depth[node] ? 0 : income[node] / 2;
    }
    int best = INT_MIN;
    for (int i = 1; i < n; i++) {
        int node = order[i];
        income[node] += income[parent[node]];
        if (near[node].len == 1) best = imax(best, income[node]);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(depth);
    free(order);
    free(income);
    return best;
}
