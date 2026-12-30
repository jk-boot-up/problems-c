#include "swim_in_rising_water.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

/* Returns whether the goal can be reached at this time; seen and stack have room for all cells. */
static bool reaches(int n, int grid[n][n], int time, bool *seen, int *stack) {
    memset(seen, 0, (size_t)(n * n) * sizeof *seen);
    int size = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int cell = stack[--size];
        if (cell == n * n - 1) return true;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || grid[r][c] > time || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    return false;
}

int swim_in_water(int n, int grid[n][n]) {
    bool *seen = xmalloc((size_t)(n * n) * sizeof *seen);
    int *stack = xmalloc((size_t)(n * n) * sizeof *stack);
    int time = imax(grid[0][0], grid[n - 1][n - 1]);
    while (!reaches(n, grid, time, seen, stack)) time++;
    free(seen);
    free(stack);
    return time;
}
