#include "shortest_path_obstacles.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int shortest_path(int m, int n, int grid[m][n], int k) {
    if (k >= m + n - 3) return m + n - 2;
    int *best = xmalloc((size_t)(m * n) * sizeof *best), result = -1; /* most removals left on a visit, or -1 */
    for (int i = 0; i < m * n; i++) best[i] = -1;
    best[0] = k;
    Vec level = {0}; /* pairs of cell r * n + c and removals left */
    vec_push(&level, 0);
    vec_push(&level, k);
    for (int steps = 0; level.len > 0 && result < 0; steps++) {
        Vec next = {0};
        for (int i = 0; i < level.len; i += 2) {
            int cell = level.data[i];
            if (cell == m * n - 1) result = steps;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n) continue;
                int left = level.data[i + 1] - grid[r][c];
                if (left <= best[r * n + c]) continue;
                best[r * n + c] = left;
                vec_push(&next, r * n + c);
                vec_push(&next, left);
            }
        }
        vec_free(&level);
        level = next;
    }
    vec_free(&level);
    free(best);
    return result;
}
