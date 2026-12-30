#include "min_edge_reversals.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

void min_edge_reversals(int n, int (*edges)[2], int *answer) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph); /* 2 * node + cost; going against an edge costs one reversal */
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], 2 * edges[i][1]);
        vec_push(&graph[edges[i][1]], 2 * edges[i][0] + 1);
    }
    size_t size = (size_t)n * sizeof(int);
    int *order = xmalloc(size), *parent = xmalloc(size), *cost = xmalloc(size), tail = 0;
    answer[0] = 0;
    parent[0] = -1;
    order[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int u = order[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i] / 2;
            if (v == parent[u]) continue;
            parent[v] = u;
            cost[v] = graph[u].data[i] % 2;
            answer[0] += cost[v];
            order[tail++] = v;
        }
    }
    for (int i = 1; i < n; i++) { /* only the edge to the parent changes its role */
        int v = order[i];
        answer[v] = answer[parent[v]] + (cost[v] == 0 ? 1 : -1);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(order);
    free(parent);
    free(cost);
}
