#include "min_taps_to_water_garden.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_taps(int n, const int *ranges) {
    int *reach = xcalloc((size_t)n + 1, sizeof *reach); /* the farthest right end by the left end */
    for (int i = 0; i <= n; i++) {
        int l = imax(0, i - ranges[i]);
        reach[l] = imax(reach[l], imin(n, i + ranges[i]));
    }
    int taps = 0, end = 0, farthest = 0;
    for (int i = 0; i < n && taps >= 0; i++) {
        farthest = imax(farthest, reach[i]);
        if (i < end) continue;
        taps = farthest > i ? taps + 1 : -1;
        end = farthest;
    }
    free(reach);
    return taps;
}
