#include "trapping_rain_water_ii.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int trap_rain_water(int m, int n, int height_map[m][n]) {
    int (*level)[n] = xmalloc((size_t)m * sizeof *level), water = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
            level[r][c] = border ? height_map[r][c] : INT_MAX;
        }
    }
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 1; r < m - 1; r++) {
            for (int c = 1; c < n - 1; c++) {
                int low = imin(imin(level[r - 1][c], level[r + 1][c]), imin(level[r][c - 1], level[r][c + 1]));
                int next = imax(height_map[r][c], low);
                if (next >= level[r][c]) continue;
                level[r][c] = next;
                changed = true;
            }
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) water += level[r][c] - height_map[r][c];
    }
    free(level);
    return water;
}
