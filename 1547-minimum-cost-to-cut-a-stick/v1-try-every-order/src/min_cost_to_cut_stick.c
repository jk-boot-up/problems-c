#include "min_cost_to_cut_stick.h"

#include <limits.h>

#include "util.h"

static int cut(int from, int to, const int *cuts, int count) {
    int best = INT_MAX;
    for (int i = 0; i < count; i++) {
        int at = cuts[i];
        if (from < at && at < to) best = imin(best, cut(from, at, cuts, count) + cut(at, to, cuts, count));
    }
    return best == INT_MAX ? 0 : best + to - from;
}

int min_cost(int n, const int *cuts, int count) { return cut(0, n, cuts, count); }
