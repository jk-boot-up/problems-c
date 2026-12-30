#include "connectable_servers.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

/* Writes the distances of all servers behind this one to row; at holds the indices of the edges at each server. */
static void measure(const Vec *at, int (*edges)[3], int node, int parent, int distance, int *row) {
    row[node] = distance;
    for (int i = 0; i < at[node].len; i++) {
        const int *e = edges[at[node].data[i]];
        int next = e[0] == node ? e[1] : e[0];
        if (next != parent) measure(at, edges, next, node, distance + e[2], row);
    }
}

void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out) {
    int n = m + 1;
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    int (*d)[n] = xmalloc((size_t)n * sizeof *d);
    for (int i = 0; i < n; i++) measure(at, edges, i, -1, 0, d[i]);
    for (int c = 0; c < n; c++) {
        out[c] = 0;
        for (int a = 0; a < n; a++) {
            if (a == c || d[a][c] % signal_speed != 0) continue;
            for (int b = a + 1; b < n; b++) {
                out[c] += b != c && d[c][b] % signal_speed == 0 && d[a][c] + d[c][b] == d[a][b];
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
    free(d);
}
