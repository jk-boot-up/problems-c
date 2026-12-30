#include "max_area_of_island.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int max_area_of_island(int m, int n, int grid[m][n]) {
    int best = 0;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] == 0 || seen[start]) continue;
        int head = 0, tail = 0;
        seen[start] = true;
        queue[tail++] = start;
        while (head < tail) {
            int cell = queue[head++];
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0 || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
        best = imax(best, tail); /* every cell of the island was in the queue once */
    }
    free(seen);
    free(queue);
    return best;
}
