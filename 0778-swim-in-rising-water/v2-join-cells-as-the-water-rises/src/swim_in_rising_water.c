#include "swim_in_rising_water.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int swim_in_water(int n, int grid[n][n]) {
    int cells = n * n, result = -1;
    int *cell_at = xmalloc((size_t)cells * sizeof *cell_at); /* the cell with a certain height */
    int *parent = xmalloc((size_t)cells * sizeof *parent);
    for (int i = 0; i < cells; i++) {
        cell_at[grid[i / n][i % n]] = i;
        parent[i] = i;
    }
    for (int time = 0; time < cells && result < 0; time++) {
        int r = cell_at[time] / n, c = cell_at[time] % n;
        for (int d = 0; d < 4; d++) {
            int a = r + DIRS[d][0], b = c + DIRS[d][1];
            if (a < 0 || b < 0 || a == n || b == n || grid[a][b] > time) continue;
            parent[find(parent, a * n + b)] = find(parent, r * n + c);
        }
        if (find(parent, 0) == find(parent, cells - 1)) result = time;
    }
    free(cell_at);
    free(parent);
    return result;
}
