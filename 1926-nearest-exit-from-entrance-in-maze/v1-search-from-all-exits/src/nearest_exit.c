#include "nearest_exit.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]) {
    int goal = entrance[0] * n + entrance[1], head = 0, tail = 0;
    int *distance = xmalloc((size_t)(m * n) * sizeof *distance), *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    for (int i = 0; i < m * n; i++) {
        int r = i / n, c = i % n;
        bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
        distance[i] = -1;
        if (!border || maze[r][c] == '+' || i == goal) continue;
        distance[i] = 0;
        queue[tail++] = i;
    }
    while (head < tail) {
        int cell = queue[head++];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || maze[r][c] == '+' || distance[r * n + c] >= 0) continue;
            distance[r * n + c] = distance[cell] + 1;
            queue[tail++] = r * n + c;
        }
    }
    int result = distance[goal];
    free(distance);
    free(queue);
    return result;
}
