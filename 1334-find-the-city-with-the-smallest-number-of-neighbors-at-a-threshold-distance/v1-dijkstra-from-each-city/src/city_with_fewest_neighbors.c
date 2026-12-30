#include "city_with_fewest_neighbors.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "vec.h"

/* Returns how many other cities are within the limit; at holds the indices of the roads at each city. */
static int reachable(const Vec *at, int (*edges)[3], int n, int start, int limit) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    Heap queue = {0}; /* distance and city */
    int found = -1;   /* the start itself does not count */
    heap_push(&queue, 0, 0, start);
    while (queue.len > 0) {
        HeapItem top = heap_pop(&queue);
        int city = (int)top.value;
        if (done[city]) continue;
        done[city] = true;
        found++;
        for (int i = 0; i < at[city].len; i++) {
            const int *road = edges[at[city].data[i]];
            int to = road[0] == city ? road[1] : road[0];
            if (!done[to] && top.key + road[2] <= limit) heap_push(&queue, top.key + road[2], 0, to);
        }
    }
    free(done);
    heap_free(&queue);
    return found;
}

int find_the_city(int n, int (*edges)[3], int m, int distance_threshold) {
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    int best = -1, fewest = n;
    for (int i = 0; i < n; i++) {
        int near = reachable(at, edges, n, i, distance_threshold);
        if (near > fewest) continue;
        fewest = near;
        best = i;
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
    return best;
}
