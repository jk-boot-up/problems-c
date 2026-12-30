#include "furthest_building.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static bool reachable(const int *h, int target, int bricks, int ladders) {
    int *climbs = xmalloc(((size_t)target + 1) * sizeof *climbs);
    long long need = 0;
    for (int i = 0; i < target; i++) climbs[i] = imax(0, h[i + 1] - h[i]);
    sort_ints(climbs, target);
    for (int i = 0; i < target - ladders; i++) need += climbs[i];
    free(climbs);
    return need <= bricks;
}

int furthest_building(const int *heights, int n, int bricks, int ladders) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (reachable(heights, mid, bricks, ladders)) lo = mid; else hi = mid - 1;
    }
    return lo;
}
