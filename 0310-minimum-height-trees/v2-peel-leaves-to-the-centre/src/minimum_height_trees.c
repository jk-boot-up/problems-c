#include "minimum_height_trees.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec find_min_height_trees(int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int *degree = xmalloc((size_t)n * sizeof *degree), *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    for (int i = 0; i < n; i++) {
        degree[i] = graph[i].len;
        if (degree[i] <= 1) queue[tail++] = i;
    }
    while (n - head > 2) { /* removes one layer of leaves */
        for (int layer_end = tail; head < layer_end; head++) {
            const Vec *next = &graph[queue[head]];
            for (int i = 0; i < next->len; i++) {
                if (--degree[next->data[i]] == 1) queue[tail++] = next->data[i];
            }
        }
    }
    Vec centre = vec_copy(queue + head, tail - head);
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(degree);
    free(queue);
    return centre;
}
