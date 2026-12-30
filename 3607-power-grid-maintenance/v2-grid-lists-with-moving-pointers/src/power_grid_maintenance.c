#include "power_grid_maintenance.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count) {
    size_t size = (size_t)c + 1;
    int *parent = xmalloc(size * sizeof *parent), *next = xcalloc(size, sizeof *next);
    Vec *members = xcalloc(size, sizeof *members), answers = {0}; /* the stations of each grid in ascending order */
    bool *off = xcalloc(size, sizeof *off);
    for (int i = 0; i <= c; i++) parent[i] = i;
    for (int i = 0; i < m; i++) parent[find(parent, connections[i][0])] = find(parent, connections[i][1]);
    for (int i = 1; i <= c; i++) vec_push(&members[find(parent, i)], i);
    for (int q = 0; q < count; q++) {
        int x = queries[q][1];
        if (queries[q][0] == 2) {
            off[x] = true;
        } else if (!off[x]) {
            vec_push(&answers, x);
        } else {
            int grid = find(parent, x);
            const Vec *list = &members[grid];
            while (next[grid] < list->len && off[list->data[next[grid]]]) next[grid]++;
            vec_push(&answers, next[grid] < list->len ? list->data[next[grid]] : -1);
        }
    }
    for (int i = 0; i <= c; i++) vec_free(&members[i]);
    free(members);
    free(parent);
    free(next);
    free(off);
    return answers;
}
