#include "cycles_in_grid.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool contains_cycle(int m, int n, char grid[m][n + 1]) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen), found = false;
    int (*stack)[2] = xmalloc((size_t)(m * n) * sizeof *stack); /* {cell, the one before it} */
    for (int start = 0; start < m * n && !found; start++) {
        if (seen[start]) continue;
        int size = 0;
        seen[start] = true;
        stack[size][0] = start;
        stack[size++][1] = -1;
        while (size > 0 && !found) {
            int cell = stack[--size][0], before = stack[size][1];
            for (int d = 0; d < 4 && !found; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1], to = r * n + c;
                if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != grid[cell / n][cell % n] || to == before) continue;
                found = seen[to];
                if (found) continue;
                seen[to] = true;
                stack[size][0] = to;
                stack[size++][1] = cell;
            }
        }
    }
    free(seen);
    free(stack);
    return found;
}
