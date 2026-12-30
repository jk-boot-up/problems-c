#include "shortest_cycle.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns the distance from a to b without the edge between them, or -1; dist and queue have room for n numbers. */
static int distance(const Vec *graph, int n, int a, int b, int *dist, int *queue) {
    int tail = 0;
    for (int i = 0; i < n; i++) dist[i] = i == a ? 0 : -1;
    queue[tail++] = a;
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i];
            if (dist[v] >= 0 || (u == a && v == b)) continue;
            dist[v] = dist[u] + 1;
            queue[tail++] = v;
        }
    }
    return dist[b];
}

int find_shortest_cycle(int n, int (*edges)[2], int m) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    int *dist = xmalloc((size_t)n * sizeof *dist), *queue = xmalloc((size_t)n * sizeof *queue), best = INT_MAX;
    for (int i = 0; i < m; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    for (int i = 0; i < m; i++) {
        int way = distance(graph, n, edges[i][0], edges[i][1], dist, queue);
        if (way > 0) best = imin(best, way + 1);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(dist);
    free(queue);
    return best == INT_MAX ? -1 : best;
}
