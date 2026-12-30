#include "twenty_one_game.h"

#include <stdlib.h>

#include "alloc.h"

double new_21_game(int n, int k, int max_pts) {
    double *win = xcalloc((size_t)(k + max_pts), sizeof *win); /* probability of a good end from each number of points */
    for (int p = k; p < k + max_pts; p++) win[p] = p <= n;
    for (int p = k - 1; p >= 0; p--) {
        for (int draw = 1; draw <= max_pts; draw++) win[p] += win[p + draw];
        win[p] /= max_pts;
    }
    double result = win[0];
    free(win);
    return result;
}
