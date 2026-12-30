#include "spreading_fire.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

/* Writes the minute at which the fire reaches each cell to fire, or INT_MAX. */
static void spread(int m, int n, int grid[m][n], int fire[m][n], int *queue) {
    int tail = 0; /* the queue holds cells as r * n + c */
    for (int i = 0; i < m * n; i++) {
        bool burns = grid[i / n][i % n] == 1;
        fire[i / n][i % n] = burns ? 0 : INT_MAX;
        if (burns) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || fire[r][c] != INT_MAX) continue;
            fire[r][c] = fire[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
}

/* Returns whether you reach the goal after waiting; time and queue have room for all cells. */
static bool arrives(int m, int n, int grid[m][n], int fire[m][n], int wait, int time[m][n], int *queue) {
    int tail = 0;
    for (int i = 0; i < m * n; i++) time[i / n][i % n] = -1; /* not visited */
    time[0][0] = wait;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n, now = time[row][col] + 1;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || time[r][c] >= 0) continue;
            if (r == m - 1 && c == n - 1 && now <= fire[r][c]) return true;
            if (now >= fire[r][c]) continue;
            time[r][c] = now;
            queue[tail++] = r * n + c;
        }
    }
    return false;
}

int maximum_minutes(int m, int n, int grid[m][n]) {
    int cells = m * n, result = 1000000000;
    int (*fire)[n] = xmalloc((size_t)m * sizeof *fire), (*time)[n] = xmalloc((size_t)m * sizeof *time);
    int *queue = xmalloc((size_t)cells * sizeof *queue);
    spread(m, n, grid, fire, queue);
    if (!arrives(m, n, grid, fire, cells, time, queue)) {
        int lo = -1, hi = cells - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (arrives(m, n, grid, fire, mid, time, queue)) lo = mid; else hi = mid - 1;
        }
        result = lo;
    }
    free(fire);
    free(time);
    free(queue);
    return result;
}
