#include "min_edge_reversals.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

/* Each entry of the graph is 2 * node + cost; going against an edge costs one reversal. */
static int walk(const Vec *graph, int node, int parent) {
    int total = 0;
    for (int i = 0; i < graph[node].len; i++) {
        int next = graph[node].data[i] / 2, cost = graph[node].data[i] % 2;
        if (next != parent) total += cost + walk(graph, next, node);
    }
    return total;
}

void min_edge_reversals(int n, int (*edges)[2], int *answer) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], 2 * edges[i][1]);
        vec_push(&graph[edges[i][1]], 2 * edges[i][0] + 1);
    }
    for (int i = 0; i < n; i++) answer[i] = walk(graph, i, -1);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
}
