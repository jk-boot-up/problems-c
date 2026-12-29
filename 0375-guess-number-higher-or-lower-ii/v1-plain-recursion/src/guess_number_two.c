#include "guess_number_two.h"

#include <limits.h>

#include "util.h"

static int cost(int lo, int hi) {
    if (lo >= hi) return 0;
    int best = INT_MAX;
    for (int x = lo; x < hi; x++) best = imin(best, x + imax(cost(lo, x - 1), cost(x + 1, hi)));
    return best;
}

int get_money_amount(int n) { return cost(1, n); }
