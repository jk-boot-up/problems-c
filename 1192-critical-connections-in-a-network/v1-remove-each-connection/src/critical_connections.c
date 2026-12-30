#include "critical_connections.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

Vec2 critical_connections(int n, int (*connections)[2], int count) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[connections[i][0]], connections[i][1]);
        vec_push(&graph[connections[i][1]], connections[i][0]);
    }
    bool *seen = xmalloc((size_t)n * sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack);
    Vec2 critical = {0};
    for (int i = 0; i < count; i++) {
        int a = connections[i][0], b = connections[i][1], size = 0, reached = 1;
        memset(seen, 0, (size_t)n * sizeof *seen);
        seen[0] = true;
        stack[size++] = 0;
        while (size > 0) {
            int u = stack[--size];
            for (int k = 0; k < graph[u].len; k++) {
                int v = graph[u].data[k];
                bool removed = (u == a && v == b) || (u == b && v == a);
                if (removed || seen[v]) continue;
                seen[v] = true;
                reached++;
                stack[size++] = v;
            }
        }
        if (reached < n) vec2_push(&critical, vec_copy(connections[i], 2));
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(stack);
    return critical;
}
