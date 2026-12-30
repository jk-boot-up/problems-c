#include "min_cost_in_time.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "vec.h"

int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n) {
    Vec *roads = xcalloc((size_t)n, sizeof *roads); /* indices of the edges at each city */
    for (int e = 0; e < m; e++) {
        vec_push(&roads[edges[e][0]], e);
        vec_push(&roads[edges[e][1]], e);
    }
    int *fastest = xmalloc((size_t)n * sizeof *fastest), result = -1;
    for (int i = 0; i < n; i++) fastest[i] = INT_MAX;
    Heap heap = {0}; /* cost, time and city */
    heap_push(&heap, fees[0], 0, 0);
    while (heap.len > 0) {
        HeapItem item = heap_pop(&heap);
        int time = (int)item.key2, city = (int)item.value;
        if (city == n - 1) {
            result = (int)item.key;
            break;
        }
        if (time >= fastest[city]) continue;
        fastest[city] = time;
        for (int i = 0; i < roads[city].len; i++) {
            const int *e = edges[roads[city].data[i]];
            int next = e[0] == city ? e[1] : e[0], arrival = time + e[2];
            if (arrival <= max_time && arrival < fastest[next]) heap_push(&heap, item.key + fees[next], arrival, next);
        }
    }
    for (int i = 0; i < n; i++) vec_free(&roads[i]);
    free(roads);
    free(fastest);
    heap_free(&heap);
    return result;
}
