#include "collect_apples.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

int min_time(int n, int (*edges)[2], const bool *has_apple) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int *parent = xcalloc((size_t)n, sizeof *parent), *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, total = 0;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        for (int i = 0; i < graph[u].len; i++) {
            int v = graph[u].data[i];
            if (v == parent[u]) continue;
            parent[v] = u;
            queue[tail++] = v;
        }
    }
    bool *marked = xcalloc((size_t)n, sizeof *marked);
    marked[0] = true;
    for (int i = 0; i < n; i++) {
        for (int u = i; has_apple[i] && !marked[u]; u = parent[u]) {
            marked[u] = true;
            total += 2;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(parent);
    free(queue);
    free(marked);
    return total;
}
