#include "cycles_in_grid.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

/* Returns false if both are already connected. */
static bool join(int *parent, int a, int b) {
    a = find(parent, a);
    b = find(parent, b);
    parent[a] = b;
    return a != b;
}

bool contains_cycle(int m, int n, char grid[m][n + 1]) {
    int *parent = xmalloc((size_t)(m * n) * sizeof *parent);
    bool found = false;
    for (int i = 0; i < m * n; i++) parent[i] = i;
    for (int i = 0; i < m * n && !found; i++) {
        int r = i / n, c = i % n;
        if (c + 1 < n && grid[r][c] == grid[r][c + 1] && !join(parent, i, i + 1)) found = true;
        if (r + 1 < m && grid[r][c] == grid[r + 1][c] && !join(parent, i, i + n)) found = true;
    }
    free(parent);
    return found;
}
