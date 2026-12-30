#include "count_unguarded.h"

#include <stdlib.h>

#include "alloc.h"

enum { EMPTY, SEEN, GUARD, WALL };

int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    char (*grid)[n] = xcalloc((size_t)m, sizeof *grid);
    int unseen = m * n - guard_count - wall_count;
    for (int i = 0; i < guard_count; i++) grid[guards[i][0]][guards[i][1]] = GUARD;
    for (int i = 0; i < wall_count; i++) grid[walls[i][0]][walls[i][1]] = WALL;
    for (int i = 0; i < 4 * guard_count; i++) {
        int dr = DIRS[i % 4][0], dc = DIRS[i % 4][1], r = guards[i / 4][0] + dr, c = guards[i / 4][1] + dc;
        for (; r >= 0 && c >= 0 && r < m && c < n && grid[r][c] < GUARD; r += dr, c += dc) {
            if (grid[r][c] == EMPTY) unseen--;
            grid[r][c] = SEEN;
        }
    }
    free(grid);
    return unseen;
}
