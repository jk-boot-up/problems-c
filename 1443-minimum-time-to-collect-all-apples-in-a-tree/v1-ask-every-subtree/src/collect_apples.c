#include "collect_apples.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

/* Returns the time needed inside the subtree of the node. */
static int subtree_time(const Vec *graph, const bool *has_apple, int node, int parent) {
    int total = 0;
    for (int i = 0; i < graph[node].len; i++) {
        int child = graph[node].data[i];
        if (child == parent) continue;
        int inside = subtree_time(graph, has_apple, child, node);
        if (inside > 0 || has_apple[child]) total += inside + 2;
    }
    return total;
}

int min_time(int n, int (*edges)[2], const bool *has_apple) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int total = subtree_time(graph, has_apple, 0, -1);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return total;
}
