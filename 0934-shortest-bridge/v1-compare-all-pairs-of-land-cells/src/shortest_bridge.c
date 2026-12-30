#include "shortest_bridge.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Adds the cells of the island at (r, c) that are not seen yet. */
static void collect(int n, int grid[n][n], bool *seen, int r, int c, int *cells, int *size) {
    if (r < 0 || c < 0 || r == n || c == n || grid[r][c] == 0 || seen[r * n + c]) return;
    seen[r * n + c] = true;
    cells[(*size)++] = r * n + c;
    collect(n, grid, seen, r + 1, c, cells, size);
    collect(n, grid, seen, r - 1, c, cells, size);
    collect(n, grid, seen, r, c + 1, cells, size);
    collect(n, grid, seen, r, c - 1, cells, size);
}

int shortest_bridge(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *cells = xmalloc((size_t)(n * n) * sizeof *cells), size = 0, first = 0, best = INT_MAX;
    for (int i = 0; i < n * n; i++) {
        collect(n, grid, seen, i / n, i % n, cells, &size);
        if (first == 0) first = size; /* the cells of the first island come first */
    }
    for (int a = 0; a < first; a++) {
        for (int b = first; b < size; b++) {
            int rows = abs(cells[a] / n - cells[b] / n), columns = abs(cells[a] % n - cells[b] % n);
            best = imin(best, rows + columns - 1);
        }
    }
    free(seen);
    free(cells);
    return best;
}
