#include "min_taps_to_water_garden.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_taps(int n, const int *ranges) {
    int *dp = xmalloc(((size_t)n + 1) * sizeof *dp); /* fewest taps for the garden up to each place */
    for (int i = 0; i <= n; i++) dp[i] = i == 0 ? 0 : n + 2;
    for (int i = 0; i <= n; i++) {
        int l = imax(0, i - ranges[i]), r = imin(n, i + ranges[i]);
        for (int x = l + 1; x <= r; x++) dp[x] = imin(dp[x], dp[l] + 1);
    }
    int taps = dp[n];
    free(dp);
    return taps > n + 1 ? -1 : taps;
}
