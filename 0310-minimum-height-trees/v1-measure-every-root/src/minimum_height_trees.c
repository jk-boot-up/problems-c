#include "minimum_height_trees.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static int height(const Vec *graph, int x, int parent) {
    int h = 0;
    for (int i = 0; i < graph[x].len; i++) {
        if (graph[x].data[i] != parent) h = imax(h, 1 + height(graph, graph[x].data[i], x));
    }
    return h;
}

Vec find_min_height_trees(int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph), best = {0};
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int lowest = n;
    for (int i = 0; i < n; i++) {
        int h = height(graph, i, -1);
        if (h < lowest) {
            lowest = h;
            best.len = 0;
        }
        if (h == lowest) vec_push(&best, i);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return best;
}
