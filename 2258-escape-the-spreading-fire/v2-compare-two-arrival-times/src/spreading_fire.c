#include "spreading_fire.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

/* Writes the minute at which the fire, or the person, reaches each cell to time, or -1. */
static void measure(int m, int n, int grid[m][n], bool fire, int time[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0; /* cells as r * n + c */
    for (int i = 0; i < m * n; i++) {
        bool start = fire ? grid[i / n][i % n] == 1 : i == 0;
        time[i / n][i % n] = start ? 0 : -1;
        if (start) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || time[r][c] >= 0) continue;
            time[r][c] = time[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
}

/* Compares the times at the goal and at its neighbours above and on the left. */
static int waiting_time(int m, int n, int fire[m][n], int person[m][n]) {
    if (person[m - 1][n - 1] < 0) return -1;
    if (fire[m - 1][n - 1] < 0) return 1000000000;
    int spare = fire[m - 1][n - 1] - person[m - 1][n - 1];
    if (spare < 0) return -1;
    bool above = person[m - 2][n - 1] >= 0 && fire[m - 2][n - 1] - person[m - 2][n - 1] > spare;
    bool left = person[m - 1][n - 2] >= 0 && fire[m - 1][n - 2] - person[m - 1][n - 2] > spare;
    return above || left ? spare : spare - 1;
}

int maximum_minutes(int m, int n, int grid[m][n]) {
    int (*fire)[n] = xmalloc((size_t)m * sizeof *fire), (*person)[n] = xmalloc((size_t)m * sizeof *person);
    measure(m, n, grid, true, fire);
    measure(m, n, grid, false, person);
    int result = waiting_time(m, n, fire, person);
    free(fire);
    free(person);
    return result;
}
