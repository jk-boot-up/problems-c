#include "burst_balloons.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_coins(const int *nums, int n) {
    int size = n + 2;
    int *a = xmalloc((size_t)size * sizeof *a); /* nums with a 1 at both ends */
    a[0] = a[size - 1] = 1;
    memcpy(a + 1, nums, (size_t)n * sizeof *a);
    int (*dp)[size] = xcalloc((size_t)size, sizeof *dp); /* dp[l][r] = most coins from the balloons between l and r */
    for (int gap = 2; gap < size; gap++) {
        for (int l = 0; l + gap < size; l++) {
            int r = l + gap;
            for (int k = l + 1; k < r; k++) { /* k bursts last */
                dp[l][r] = imax(dp[l][r], dp[l][k] + a[l] * a[k] * a[r] + dp[k][r]);
            }
        }
    }
    int result = dp[0][size - 1];
    free(dp);
    free(a);
    return result;
}
