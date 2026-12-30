#include "delete_operation_two_strings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* longest common subsequence with the first j letters of word2 */
    for (int i = 1; i <= m; i++) {
        int diag = 0;
        for (int j = 1; j <= n; j++) {
            int up = dp[j];
            dp[j] = word1[i - 1] == word2[j - 1] ? diag + 1 : imax(dp[j], dp[j - 1]);
            diag = up;
        }
    }
    int common = dp[n];
    free(dp);
    return m + n - 2 * common;
}
