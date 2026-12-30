#include "nearest_exit.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]) {
    int start = entrance[0] * n + entrance[1], head = 0, tail = 0, result = -1;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    seen[start] = true;
    queue[tail++] = start;
    for (int steps = 0; head < tail && result < 0; steps++) {
        for (int level_end = tail; head < level_end && result < 0; head++) {
            int row = queue[head] / n, column = queue[head] % n;
            bool border = row == 0 || column == 0 || row == m - 1 || column == n - 1;
            if (border && steps > 0) result = steps;
            for (int d = 0; d < 4; d++) {
                int r = row + DIRS[d][0], c = column + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || maze[r][c] != '.' || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(seen);
    free(queue);
    return result;
}
