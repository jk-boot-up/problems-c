#include "connectable_servers.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

/* Returns the number of fitting servers from this one on; at holds the indices of the edges at each server. */
static int fitting(const Vec *at, int (*edges)[3], int speed, int node, int parent, int distance) {
    int found = distance % speed == 0;
    for (int i = 0; i < at[node].len; i++) {
        const int *e = edges[at[node].data[i]];
        int next = e[0] == node ? e[1] : e[0];
        if (next != parent) found += fitting(at, edges, speed, next, node, distance + e[2]);
    }
    return found;
}

void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out) {
    int n = m + 1;
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    for (int c = 0; c < n; c++) {
        int before = 0;
        out[c] = 0;
        for (int i = 0; i < at[c].len; i++) {
            const int *e = edges[at[c].data[i]];
            int branch = fitting(at, edges, signal_speed, e[0] == c ? e[1] : e[0], c, e[2]);
            out[c] += before * branch;
            before += branch;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
}
