#include "guess_number_two.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int get_money_amount(int n) {
    int (*cost)[n + 2] = xcalloc((size_t)n + 2, sizeof *cost); /* cost[lo][hi]: if the secret is from lo to hi */
    for (int lo = n - 1; lo > 0; lo--) {
        for (int hi = lo + 1; hi <= n; hi++) {
            cost[lo][hi] = INT_MAX;
            for (int x = lo; x < hi; x++) {
                cost[lo][hi] = imin(cost[lo][hi], x + imax(cost[lo][x - 1], cost[x + 1][hi]));
            }
        }
    }
    int result = cost[1][n];
    free(cost);
    return result;
}
