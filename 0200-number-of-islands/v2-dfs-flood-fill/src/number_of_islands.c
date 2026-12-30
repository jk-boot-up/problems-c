#include "number_of_islands.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_islands(int m, int n, char grid[m][n + 1]) {
    int islands = 0;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack); /* cell (r, c) is stored as r * n + c */
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != '1') continue;
        islands++;
        int top = 0;
        stack[top++] = start;
        grid[start / n][start % n] = '0';
        while (top > 0) {
            int cell = stack[--top];
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == '1') {
                    grid[r][c] = '0';
                    stack[top++] = r * n + c;
                }
            }
        }
    }
    free(stack);
    return islands;
}
