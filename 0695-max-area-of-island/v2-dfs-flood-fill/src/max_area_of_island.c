#include "max_area_of_island.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int max_area_of_island(int m, int n, int grid[m][n]) {
    int best = 0;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack);
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != 1) continue;
        int area = 0, size = 0;
        stack[size++] = start;
        grid[start / n][start % n] = 0; /* sink the land we have seen */
        while (size > 0) {
            int cell = stack[--size];
            area++;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != 1) continue;
                grid[r][c] = 0;
                stack[size++] = r * n + c;
            }
        }
        best = imax(best, area);
    }
    free(stack);
    return best;
}
