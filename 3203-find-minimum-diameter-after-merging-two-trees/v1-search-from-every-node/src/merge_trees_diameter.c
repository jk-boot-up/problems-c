#include "merge_trees_diameter.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static void radius_and_diameter(int (*edges)[2], int edge_count, int *radius, int *diameter) {
    int n = edge_count + 1;
    Vec *near = xcalloc((size_t)n, sizeof *near);
    for (int i = 0; i < edge_count; i++) {
        vec_push(&near[edges[i][0]], edges[i][1]);
        vec_push(&near[edges[i][1]], edges[i][0]);
    }
    int (*queue)[3] = xmalloc((size_t)n * sizeof *queue); /* node, the node before it, distance */
    *radius = n;
    *diameter = 0;
    for (int start = 0; start < n; start++) {
        int tail = 1;
        queue[0][0] = start;
        queue[0][1] = -1;
        queue[0][2] = 0;
        for (int head = 0; head < tail; head++) {
            const Vec *list = &near[queue[head][0]];
            for (int i = 0; i < list->len; i++) {
                if (list->data[i] == queue[head][1]) continue;
                queue[tail][0] = list->data[i];
                queue[tail][1] = queue[head][0];
                queue[tail++][2] = queue[head][2] + 1;
            }
        }
        int far = queue[tail - 1][2];
        *radius = imin(*radius, far);
        *diameter = imax(*diameter, far);
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(queue);
}

int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n) {
    int radius1, diameter1, radius2, diameter2;
    radius_and_diameter(edges1, m, &radius1, &diameter1);
    radius_and_diameter(edges2, n, &radius2, &diameter2);
    return imax(imax(diameter1, diameter2), radius1 + 1 + radius2);
}
