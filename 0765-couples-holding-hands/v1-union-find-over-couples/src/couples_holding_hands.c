#include "couples_holding_hands.h"

#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int min_swaps_couples(const int *row, int n) {
    int *parent = xmalloc((size_t)n * sizeof *parent), swaps = 0;
    for (int i = 0; i < n / 2; i++) parent[i] = i;
    for (int i = 0; i < n; i += 2) {
        int a = find(parent, row[i] / 2), b = find(parent, row[i + 1] / 2);
        if (a == b) continue;
        parent[a] = b;
        swaps++;
    }
    free(parent);
    return swaps;
}
