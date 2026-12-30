#include "wildcard_matching.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_match(const char *s, const char *p) {
    int m = (int)strlen(s), n = (int)strlen(p);
    bool (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp); /* dp[i][j]: the first j of p match the first i of s */
    dp[0][0] = true;
    for (int j = 1; j <= n && p[j - 1] == '*'; j++) dp[0][j] = true;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            char c = p[j - 1];
            if (c == '*') dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else dp[i][j] = (c == '?' || c == s[i - 1]) && dp[i - 1][j - 1];
        }
    }
    bool result = dp[m][n];
    free(dp);
    return result;
}
