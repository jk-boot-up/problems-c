#include "minimum_delete_sum.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int minimum_delete_sum(const char *s1, const char *s2) {
    int n = (int)strlen(s2);
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* cost for the first j letters of s2 */
    for (int j = 1; j <= n; j++) dp[j] = dp[j - 1] + s2[j - 1];
    for (; *s1; s1++) {
        int diag = dp[0];
        dp[0] += *s1;
        for (int j = 1; j <= n; j++) {
            int up = dp[j];
            dp[j] = *s1 == s2[j - 1] ? diag : imin(up + *s1, dp[j - 1] + s2[j - 1]);
            diag = up;
        }
    }
    int result = dp[n];
    free(dp);
    return result;
}
