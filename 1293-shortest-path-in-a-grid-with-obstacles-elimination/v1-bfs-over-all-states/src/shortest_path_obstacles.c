#include "shortest_path_obstacles.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int shortest_path(int m, int n, int grid[m][n], int k) {
    int layers = k + 1, states = m * n * layers, tail = 0, result = -1; /* state: (r * n + c) * layers + used */
    int *queue = xmalloc((size_t)states * sizeof *queue), *steps = xmalloc((size_t)states * sizeof *steps);
    for (int i = 0; i < states; i++) steps[i] = -1; /* not visited */
    steps[0] = 0;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int state = queue[head], cell = state / layers;
        if (cell == m * n - 1) {
            result = steps[state];
            break;
        }
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n) continue;
            int used = state % layers + grid[r][c], next = (r * n + c) * layers + used;
            if (used > k || steps[next] >= 0) continue;
            steps[next] = steps[state] + 1;
            queue[tail++] = next;
        }
    }
    free(queue);
    free(steps);
    return result;
}
