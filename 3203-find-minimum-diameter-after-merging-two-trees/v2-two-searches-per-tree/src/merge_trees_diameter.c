#include "merge_trees_diameter.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns a node with the largest distance from start and stores this distance. */
static int farthest(const Vec *near, int n, int start, int *far) {
    int *distance = xmalloc((size_t)n * sizeof *distance), *queue = xmalloc((size_t)n * sizeof *queue), tail = 0;
    for (int i = 0; i < n; i++) distance[i] = -1;
    distance[start] = 0;
    queue[tail++] = start;
    for (int head = 0; head < tail; head++) {
        const Vec *list = &near[queue[head]];
        for (int i = 0; i < list->len; i++) {
            int to = list->data[i];
            if (distance[to] >= 0) continue;
            distance[to] = distance[queue[head]] + 1;
            queue[tail++] = to;
        }
    }
    int node = queue[tail - 1];
    *far = distance[node];
    free(distance);
    free(queue);
    return node;
}

static int diameter(int (*edges)[2], int edge_count) {
    int n = edge_count + 1, length;
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < edge_count; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int end = farthest(near, n, 0, &length);
    farthest(near, n, end, &length);
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    return length;
}

int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n) {
    int a = diameter(edges1, m), b = diameter(edges2, n);
    return imax(imax(a, b), (a + 1) / 2 + (b + 1) / 2 + 1);
}
