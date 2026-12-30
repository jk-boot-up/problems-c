#include "dungeon_game.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int calculate_minimum_hp(int m, int n, int dungeon[m][n]) {
    int *need = xmalloc((size_t)(n + 1) * sizeof *need); /* health needed before each room of a row */
    for (int c = 0; c <= n; c++) need[c] = INT_MAX / 2;
    need[n - 1] = 1; /* after the last room */
    for (int r = m - 1; r >= 0; r--) {
        for (int c = n - 1; c >= 0; c--) need[c] = imax(1, imin(need[c], need[c + 1]) - dungeon[r][c]);
    }
    int result = need[0];
    free(need);
    return result;
}
