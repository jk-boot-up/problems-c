#include "biggest_rhombus_sums.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Adds the sum to the up to three largest different ones. */
static void add(Vec *best, int sum) {
    int at = 0;
    while (at < best->len && best->data[at] > sum) at++;
    if (at == 3 || (at < best->len && best->data[at] == sum)) return;
    if (best->len < 3) vec_push(best, 0);
    for (int i = best->len - 1; i > at; i--) best->data[i] = best->data[i - 1];
    best->data[at] = sum;
}

Vec get_biggest_three(int m, int n, int grid[m][n]) {
    int (*down)[n + 2] = xcalloc((size_t)m + 1, sizeof *down), (*up)[n + 2] = xcalloc((size_t)m + 1, sizeof *up);
    for (int r = 1; r <= m; r++) {
        for (int c = 1; c <= n; c++) {
            down[r][c] = down[r - 1][c - 1] + grid[r - 1][c - 1];
            up[r][c] = up[r - 1][c + 1] + grid[r - 1][c - 1];
        }
    }
    Vec best = {0};
    for (int r = 1; r <= m; r++) {
        for (int c = 1; c <= n; c++) {
            add(&best, grid[r - 1][c - 1]);
            for (int s = 1; s < imin(imin(r, m - r + 1), imin(c, n - c + 1)); s++) {
                int sum = down[r][c + s] - down[r - s][c]; /* top to right, without the top */
                sum += down[r + s][c] - down[r][c - s];    /* left to bottom, without the left */
                sum += up[r][c - s] - up[r - s][c];        /* top to left, without the top */
                sum += up[r + s][c] - up[r][c + s];        /* right to bottom, without the right */
                sum += grid[r - s - 1][c - 1] - grid[r + s - 1][c - 1];
                add(&best, sum);
            }
        }
    }
    free(down);
    free(up);
    return best;
}
