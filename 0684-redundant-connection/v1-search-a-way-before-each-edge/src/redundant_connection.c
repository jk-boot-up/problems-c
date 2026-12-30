#include "redundant_connection.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

static bool connected(const Vec *graph, int node, int goal, bool *seen) {
    if (node == goal) return true;
    seen[node] = true;
    for (int i = 0; i < graph[node].len; i++) {
        int next = graph[node].data[i];
        if (!seen[next] && connected(graph, next, goal, seen)) return true;
    }
    return false;
}

int find_redundant_connection(int (*edges)[2], int n) {
    Vec *graph = xcalloc((size_t)n + 1, sizeof *graph); /* the neighbours of each node */
    bool *seen = xmalloc((size_t)(n + 1) * sizeof *seen);
    int redundant = -1;
    for (int i = 0; i < n && redundant < 0; i++) {
        int a = edges[i][0], b = edges[i][1];
        memset(seen, 0, (size_t)(n + 1) * sizeof *seen);
        if (connected(graph, a, b, seen)) redundant = i;
        vec_push(&graph[a], b);
        vec_push(&graph[b], a);
    }
    for (int i = 0; i <= n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    return redundant;
}
