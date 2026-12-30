#include "remove_conflicting_pair.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

long long max_subarrays(int n, int (*conflicting_pairs)[2], int p) {
    int *limit = xmalloc(((size_t)n + 1) * sizeof *limit); /* a part that ends here must start behind this number */
    long long best = 0;
    for (int removed = 0; removed < p; removed++) {
        memset(limit, 0, ((size_t)n + 1) * sizeof *limit);
        for (int i = 0; i < p; i++) {
            int a = conflicting_pairs[i][0], b = conflicting_pairs[i][1];
            if (i != removed) limit[imax(a, b)] = imax(limit[imax(a, b)], imin(a, b));
        }
        long long count = 0;
        for (int r = 1; r <= n; r++) {
            limit[r] = imax(limit[r], limit[r - 1]);
            count += r - limit[r];
        }
        best = lmax(best, count);
    }
    free(limit);
    return best;
}
