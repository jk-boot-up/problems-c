#include "robot_money.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns the largest profit from the cell on if left robbers can still be ignored; memo holds INT_MIN if unknown. */
static int profit(int m, int n, int coins[m][n], int memo[m][n][3], int r, int c, int left) {
    if (r == m || c == n) return INT_MIN / 2;
    if (memo[r][c][left] != INT_MIN) return memo[r][c][left];
    int rest = imax(profit(m, n, coins, memo, r + 1, c, left), profit(m, n, coins, memo, r, c + 1, left));
    bool goal = r == m - 1 && c == n - 1;
    int best = coins[r][c] + (goal ? 0 : rest);
    if (coins[r][c] < 0 && left > 0) {
        rest = imax(profit(m, n, coins, memo, r + 1, c, left - 1), profit(m, n, coins, memo, r, c + 1, left - 1));
        best = imax(best, goal ? 0 : rest);
    }
    return memo[r][c][left] = best;
}

int maximum_amount(int m, int n, int coins[m][n]) {
    int (*memo)[n][3] = xmalloc((size_t)m * sizeof *memo);
    for (int i = 0; i < m * n * 3; i++) memo[i / 3 / n][i / 3 % n][i % 3] = INT_MIN;
    int result = profit(m, n, coins, memo, 0, 0, 2);
    free(memo);
    return result;
}
