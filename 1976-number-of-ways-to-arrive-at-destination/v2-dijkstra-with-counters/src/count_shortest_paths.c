#include "count_shortest_paths.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "vec.h"

int count_paths(int n, int (*roads)[3], int m) {
    Vec *near = xcalloc((size_t)n, sizeof *near); /* indices of the roads at each place */
    for (int i = 0; i < m; i++) {
        vec_push(&near[roads[i][0]], i);
        vec_push(&near[roads[i][1]], i);
    }
    long long *time = xmalloc((size_t)n * sizeof *time);
    int *ways = xcalloc((size_t)n, sizeof *ways);
    for (int i = 0; i < n; i++) time[i] = LLONG_MAX;
    time[0] = 0;
    ways[0] = 1;
    Heap heap = {0}; /* time and place */
    heap_push(&heap, 0, 0, 0);
    while (heap.len > 0) {
        HeapItem item = heap_pop(&heap);
        int node = (int)item.value;
        if (item.key > time[node]) continue;
        for (int i = 0; i < near[node].len; i++) {
            const int *road = roads[near[node].data[i]];
            int to = road[0] == node ? road[1] : road[0];
            long long t = item.key + road[2];
            if (t < time[to]) {
                time[to] = t;
                ways[to] = ways[node];
                heap_push(&heap, t, 0, to);
            } else if (t == time[to]) {
                ways[to] = (ways[to] + ways[node]) % 1000000007;
            }
        }
    }
    int result = ways[n - 1];
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(time);
    free(ways);
    heap_free(&heap);
    return result;
}
