#include "find_if_path_exists.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join(int *parent, int *size, int a, int b) {
    a = find(parent, a);
    b = find(parent, b);
    if (a == b) return;
    if (size[a] < size[b]) swap_int(&a, &b); /* the smaller tree goes below the larger one */
    parent[b] = a;
    size[a] += size[b];
}

bool valid_path(int n, int (*edges)[2], int count, int source, int destination) {
    int *parent = xmalloc((size_t)n * sizeof *parent), *size = xmalloc((size_t)n * sizeof *size);
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        size[i] = 1;
    }
    for (int i = 0; i < count; i++) join(parent, size, edges[i][0], edges[i][1]);
    bool result = find(parent, source) == find(parent, destination);
    free(parent);
    free(size);
    return result;
}
