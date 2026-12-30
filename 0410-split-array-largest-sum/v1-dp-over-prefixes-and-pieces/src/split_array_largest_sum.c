#include "split_array_largest_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int split_array(const int *nums, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
    int (*best)[n + 1] = xmalloc(((size_t)k + 1) * sizeof *best); /* best[j][i]: the first i numbers in j parts */
    for (int j = 0; j <= k; j++) {
        for (int i = 0; i <= n; i++) best[j][i] = INT_MAX; /* not possible */
    }
    best[0][0] = 0;
    for (int j = 1; j <= k; j++) {
        for (int i = 1; i <= n; i++) {
            for (int p = j - 1; p < i; p++) best[j][i] = imin(best[j][i], imax(best[j - 1][p], prefix[i] - prefix[p]));
        }
    }
    int result = best[k][n];
    free(prefix);
    free(best);
    return result;
}
