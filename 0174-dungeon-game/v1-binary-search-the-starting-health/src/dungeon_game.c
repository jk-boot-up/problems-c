#include "dungeon_game.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static bool survives(int m, int n, int dungeon[m][n], int start) {
    int *health = xcalloc((size_t)n, sizeof *health); /* most health in each room of a row; 0 = no way */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int before = r == 0 && c == 0 ? start : imax(health[c], c > 0 ? health[c - 1] : 0);
            health[c] = before > 0 ? imax(0, before + dungeon[r][c]) : 0;
        }
    }
    bool result = health[n - 1] > 0;
    free(health);
    return result;
}

int calculate_minimum_hp(int m, int n, int dungeon[m][n]) {
    int lo = 1, hi = 1000 * (m + n) + 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (survives(m, n, dungeon, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
