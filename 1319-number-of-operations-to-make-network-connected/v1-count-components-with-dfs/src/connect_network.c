#include "connect_network.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

int make_connected(int n, int (*connections)[2], int count) {
    if (count < n - 1) return -1;
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[connections[i][0]], connections[i][1]);
        vec_push(&graph[connections[i][1]], connections[i][0]);
    }
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, parts = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        parts++;
        seen[i] = true;
        stack[size++] = i;
        while (size > 0) {
            const Vec *next = &graph[stack[--size]];
            for (int k = 0; k < next->len; k++) {
                if (seen[next->data[k]]) continue;
                seen[next->data[k]] = true;
                stack[size++] = next->data[k];
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(stack);
    return parts - 1;
}
