#include "russian_doll_envelopes.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_envelopes(int (*envelopes)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), *dp = xcalloc((size_t)n, sizeof *dp), best = 0;
    memcpy(e, envelopes, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_first);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (e[j][0] < e[i][0] && e[j][1] < e[i][1]) dp[i] = imax(dp[i], dp[j]);
        }
        best = imax(best, ++dp[i]);
    }
    free(e);
    free(dp);
    return best;
}
