#include "redundant_connection.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int find(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]]; /* shorten the way for later */
        x = parent[x];
    }
    return x;
}

int find_redundant_connection(int (*edges)[2], int n) {
    int *parent = xmalloc((size_t)(n + 1) * sizeof *parent), *size = xmalloc((size_t)(n + 1) * sizeof *size);
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
        size[i] = 1;
    }
    int redundant = -1;
    for (int i = 0; i < n && redundant < 0; i++) {
        int a = find(parent, edges[i][0]), b = find(parent, edges[i][1]);
        if (a == b) {
            redundant = i; /* its ends were joined already */
            continue;
        }
        if (size[a] < size[b]) swap_int(&a, &b);
        parent[b] = a;
        size[a] += size[b];
    }
    free(parent);
    free(size);
    return redundant;
}
