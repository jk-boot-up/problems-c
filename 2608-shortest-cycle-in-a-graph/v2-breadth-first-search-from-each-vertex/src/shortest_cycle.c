#include "shortest_cycle.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int find_shortest_cycle(int n, int (*edges)[2], int m) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < m; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    size_t size = (size_t)n * sizeof(int);
    int *dist = xmalloc(size), *parent = xmalloc(size), *queue = xmalloc(size), best = INT_MAX;
    for (int s = 0; s < n; s++) {
        int tail = 0;
        for (int i = 0; i < n; i++) dist[i] = i == s ? 0 : -1;
        parent[s] = -1;
        queue[tail++] = s;
        for (int head = 0; head < tail; head++) {
            int u = queue[head];
            for (int i = 0; i < graph[u].len; i++) {
                int v = graph[u].data[i];
                if (dist[v] < 0) {
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    queue[tail++] = v;
                } else if (v != parent[u]) {
                    best = imin(best, dist[u] + dist[v] + 1);
                }
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(dist);
    free(parent);
    free(queue);
    return best == INT_MAX ? -1 : best;
}
