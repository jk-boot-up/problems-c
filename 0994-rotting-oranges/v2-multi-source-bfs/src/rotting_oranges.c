#include "rotting_oranges.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int oranges_rotting(int m, int n, int grid[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue); /* cells as r * n + c */
    int head = 0, tail = 0, fresh = 0, minutes = 0;
    for (int i = 0; i < m * n; i++) {
        if (grid[i / n][i % n] == 2) queue[tail++] = i;
        else if (grid[i / n][i % n] == 1) fresh++;
    }
    while (fresh > 0 && head < tail) {
        minutes++;
        for (int level_end = tail; head < level_end; head++) {
            for (int d = 0; d < 4; d++) {
                int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != 1) continue;
                grid[r][c] = 2;
                fresh--;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(queue);
    return fresh == 0 ? minutes : -1;
}
