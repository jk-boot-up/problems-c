#include "minimum_cost_walk.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out) {
    Vec *near = xcalloc((size_t)n, sizeof *near), cost = {0}; /* near: indices of the edges at each node */
    for (int e = 0; e < m; e++) {
        vec_push(&near[edges[e][0]], e);
        vec_push(&near[edges[e][1]], e);
    }
    int *label = xmalloc((size_t)n * sizeof *label), *queue = xmalloc((size_t)n * sizeof *queue);
    for (int i = 0; i < n; i++) label[i] = -1;
    for (int start = 0; start < n; start++) {
        if (label[start] >= 0) continue;
        int all = -1, head = 0, tail = 0; /* all: AND of the weights of this component */
        label[start] = cost.len;
        queue[tail++] = start;
        while (head < tail) {
            int node = queue[head++];
            for (int i = 0; i < near[node].len; i++) {
                const int *e = edges[near[node].data[i]];
                int next = e[0] == node ? e[1] : e[0];
                all &= e[2];
                if (label[next] >= 0) continue;
                label[next] = cost.len;
                queue[tail++] = next;
            }
        }
        vec_push(&cost, all);
    }
    for (int i = 0; i < count; i++) {
        int a = label[query[i][0]], b = label[query[i][1]];
        out[i] = a == b ? cost.data[a] : -1;
    }
    for (int i = 0; i < n; i++) vec_free(&near[i]);
    free(near);
    vec_free(&cost);
    free(label);
    free(queue);
}
