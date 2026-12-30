#include "robot_money.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_amount(int m, int n, int coins[m][n]) {
    int (*best)[3] = xmalloc(((size_t)n + 1) * sizeof *best); /* best[0]: border on the left */
    for (int c = 0; c <= n; c++) {
        for (int k = 0; k < 3; k++) best[c][k] = c == 1 ? 0 : INT_MIN / 2; /* the first cell needs a predecessor */
    }
    for (int r = 0; r < m; r++) {
        for (int c = 1; c <= n; c++) {
            for (int k = 2; k >= 0; k--) {
                int value = imax(best[c][k], best[c - 1][k]) + coins[r][c - 1];
                if (k > 0) value = imax(value, imax(best[c][k - 1], best[c - 1][k - 1]));
                best[c][k] = value;
            }
        }
    }
    int result = best[n][2];
    free(best);
    return result;
}
