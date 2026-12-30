#include "sum_of_distances.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

void sum_of_distances_in_tree(int n, int (*edges)[2], int *out) {
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int *distance = xmalloc((size_t)n * sizeof *distance), *queue = xmalloc((size_t)n * sizeof *queue);
    for (int start = 0; start < n; start++) {
        int head = 0, tail = 0;
        for (int i = 0; i < n; i++) distance[i] = -1;
        distance[start] = out[start] = 0;
        queue[tail++] = start;
        while (head < tail) {
            int node = queue[head++];
            out[start] += distance[node];
            for (int i = 0; i < near[node].len; i++) {
                int to = near[node].data[i];
                if (distance[to] >= 0) continue;
                distance[to] = distance[node] + 1;
                queue[tail++] = to;
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(distance);
    free(queue);
}
