#include "champagne_tower.h"

#include <math.h>
#include <stdlib.h>

#include "alloc.h"

/* Returns how much arrives at the glass; memo holds the known amounts, or -1. */
static double amount(double *memo, int poured, int row, int glass) {
    if (glass < 0 || glass > row) return 0;
    if (row == 0) return poured;
    double *known = &memo[row * (row + 1) / 2 + glass];
    if (*known < 0) {
        double left = amount(memo, poured, row - 1, glass - 1) - 1, right = amount(memo, poured, row - 1, glass) - 1;
        *known = (fmax(0, left) + fmax(0, right)) / 2;
    }
    return *known;
}

double champagne_tower(int poured, int query_row, int query_glass) {
    int glasses = (query_row + 1) * (query_row + 2) / 2;
    double *memo = xmalloc((size_t)glasses * sizeof *memo);
    for (int i = 0; i < glasses; i++) memo[i] = -1;
    double result = fmin(1, amount(memo, poured, query_row, query_glass));
    free(memo);
    return result;
}
