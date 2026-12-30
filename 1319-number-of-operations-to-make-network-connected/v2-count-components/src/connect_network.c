#include "connect_network.h"

#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int make_connected(int n, int (*connections)[2], int count) {
    if (count < n - 1) return -1;
    int *parent = xmalloc((size_t)n * sizeof *parent), parts = n;
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) {
        int a = find(parent, connections[i][0]), b = find(parent, connections[i][1]);
        if (a == b) continue;
        parent[a] = b;
        parts--;
    }
    free(parent);
    return parts - 1;
}
