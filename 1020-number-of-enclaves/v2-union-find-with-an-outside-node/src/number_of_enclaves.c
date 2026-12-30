#include "number_of_enclaves.h"

#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join(int *parent, int a, int b) { parent[find(parent, a)] = find(parent, b); }

int num_enclaves(int m, int n, int grid[m][n]) {
    int outside = m * n, enclosed = 0; /* one more node, joined with all land at the border */
    int *parent = xmalloc((size_t)(outside + 1) * sizeof *parent);
    for (int i = 0; i <= outside; i++) parent[i] = i;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            int cell = r * n + c;
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) join(parent, cell, outside);
            if (r > 0 && grid[r - 1][c] == 1) join(parent, cell, cell - n);
            if (c > 0 && grid[r][c - 1] == 1) join(parent, cell, cell - 1);
        }
    }
    for (int i = 0; i < outside; i++) enclosed += grid[i / n][i % n] == 1 && find(parent, i) != find(parent, outside);
    free(parent);
    return enclosed;
}
