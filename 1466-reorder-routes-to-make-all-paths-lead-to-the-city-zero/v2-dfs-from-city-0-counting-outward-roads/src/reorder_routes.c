#include "reorder_routes.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

int min_reorder(int n, int (*connections)[2], int count) {
    Vec *roads = xcalloc((size_t)n, sizeof *roads); /* the roads at each city, by index */
    for (int i = 0; i < count; i++) {
        vec_push(&roads[connections[i][0]], i);
        vec_push(&roads[connections[i][1]], i);
    }
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, flips = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int u = stack[--size];
        for (int i = 0; i < roads[u].len; i++) {
            const int *road = connections[roads[u].data[i]];
            bool away = road[0] == u;
            int next = away ? road[1] : road[0];
            if (seen[next]) continue;
            seen[next] = true;
            flips += away;
            stack[size++] = next;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&roads[i]);
    free(roads);
    free(seen);
    free(stack);
    return flips;
}
