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
    int *parent = xmalloc((size_t)n * sizeof *parent), *size = xmalloc((size_t)n * sizeof *size); /* size of each subtree */
    int *order = xcalloc((size_t)n, sizeof *order), found = 1; /* from the root 0 down */
    parent[0] = -1;
    for (int i = 0; i < n; i++) {
        int node = order[i];
        size[i] = 1;
        for (int k = 0; k < near[node].len; k++) {
            int child = near[node].data[k];
            if (child == parent[node]) continue;
            parent[child] = node;
            order[found++] = child;
        }
    }
    out[0] = 0;
    for (int i = n - 1; i > 0; i--) {
        size[parent[order[i]]] += size[order[i]];
        out[0] += size[order[i]]; /* each node of this subtree uses the edge to the parent */
    }
    for (int i = 1; i < n; i++) out[order[i]] = out[parent[order[i]]] + n - 2 * size[order[i]];
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    free(parent);
    free(size);
    free(order);
}
