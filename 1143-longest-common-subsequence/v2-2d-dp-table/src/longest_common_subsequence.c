#include "longest_common_subsequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int longest_common_subsequence(const char *text1, const char *text2) {
    int m = (int)strlen(text1), n = (int)strlen(text2);
    int (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp);
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dp[i][j] = text1[i - 1] == text2[j - 1] ? dp[i - 1][j - 1] + 1 : imax(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    int result = dp[m][n];
    free(dp);
    return result;
}
