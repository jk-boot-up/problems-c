#include "min_cost_valid_path.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"

int min_cost(int m, int n, int grid[m][n]) {
    static const int MOVES[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int cells = m * n, *cost = xmalloc((size_t)cells * sizeof *cost);
    int *deque = xmalloc((4 * (size_t)cells + 2) * sizeof *deque); /* each cell enters at most twice; starts in the middle */
    int head = 2 * cells, tail = head;
    for (int i = 0; i < cells; i++) cost[i] = INT_MAX;
    cost[0] = 0;
    deque[tail++] = 0;
    while (head < tail) {
        int cell = deque[head++], row = cell / n, col = cell % n;
        for (int d = 0; d < 4; d++) {
            int r = row + MOVES[d][0], c = col + MOVES[d][1];
            if (r < 0 || c < 0 || r == m || c == n) continue;
            int step = grid[row][col] == d + 1 ? 0 : 1, to = r * n + c;
            if (cost[cell] + step >= cost[to]) continue;
            cost[to] = cost[cell] + step;
            if (step == 0) deque[--head] = to;
            else deque[tail++] = to;
        }
    }
    int result = cost[cells - 1];
    free(cost);
    free(deque);
    return result;
}
