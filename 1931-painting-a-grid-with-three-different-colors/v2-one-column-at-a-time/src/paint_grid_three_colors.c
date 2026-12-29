#include "paint_grid_three_colors.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000000007

enum { ROWS_MAX = 5, COLUMNS_MAX = 48 }; /* 3 * 2 * 2 * 2 * 2 columns without equal neighbours */

/* Adds all columns that start with the first r colors of column. */
static void build(int m, int r, int column[ROWS_MAX], int (*columns)[ROWS_MAX], int *count) {
    if (r == m) {
        memcpy(columns[(*count)++], column, sizeof *columns);
        return;
    }
    for (int color = 0; color < 3; color++) {
        if (r > 0 && column[r - 1] == color) continue;
        column[r] = color;
        build(m, r + 1, column, columns, count);
    }
}

int color_the_grid(int m, int n) {
    int columns[COLUMNS_MAX][ROWS_MAX], column[ROWS_MAX] = {0}, count = 0;
    bool fits[COLUMNS_MAX][COLUMNS_MAX];
    long long ways[COLUMNS_MAX], next[COLUMNS_MAX], total = 0; /* ways per last column */
    build(m, 0, column, columns, &count);
    for (int a = 0; a < count; a++) {
        ways[a] = 1;
        for (int b = 0; b < count; b++) {
            fits[a][b] = true;
            for (int r = 0; r < m; r++) fits[a][b] &= columns[a][r] != columns[b][r];
        }
    }
    for (int c = 1; c < n; c++) {
        for (int a = 0; a < count; a++) {
            next[a] = 0;
            for (int b = 0; b < count; b++) next[a] += fits[a][b] ? ways[b] : 0;
            next[a] %= MOD;
        }
        memcpy(ways, next, (size_t)count * sizeof *ways);
    }
    for (int a = 0; a < count; a++) total += ways[a];
    return (int)(total % MOD);
}
