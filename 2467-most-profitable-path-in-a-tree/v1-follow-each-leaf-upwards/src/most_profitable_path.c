#include "most_profitable_path.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static void explore(const Vec *near, int *parent, int *depth, int node, int from) {
    parent[node] = from;
    depth[node] = from < 0 ? 0 : depth[from] + 1;
    for (int i = 0; i < near[node].len; i++) {
        if (near[node].data[i] != from) explore(near, parent, depth, near[node].data[i], node);
    }
}

int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *parent = xmalloc((size_t)n * sizeof *parent), *depth = xmalloc((size_t)n * sizeof *depth);
    int *bob_time = xmalloc((size_t)n * sizeof *bob_time), best = INT_MIN;
    explore(near, parent, depth, 0, -1);
    for (int i = 0; i < n; i++) bob_time[i] = n; /* never */
    for (int node = bob, time = 0; node >= 0; node = parent[node]) bob_time[node] = time++;
    for (int leaf = 1; leaf < n; leaf++) {
        if (near[leaf].len > 1) continue;
        int income = 0;
        for (int node = leaf; node >= 0; node = parent[node]) {
            if (depth[node] < bob_time[node]) income += amount[node];
            else if (depth[node] == bob_time[node]) income += amount[node] / 2;
        }
        best = imax(best, income);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(depth);
    free(bob_time);
    return best;
}
