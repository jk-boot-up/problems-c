#include "regular_expression_matching.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_match(const char *s, const char *p) {
    int m = (int)strlen(s), n = (int)strlen(p);
    bool (*dp)[n + 1] = xcalloc((size_t)m + 1, sizeof *dp); /* dp[i][j]: p from j on matches s from i on */
    dp[m][n] = true;
    for (int i = m; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            bool first = i < m && (p[j] == s[i] || p[j] == '.');
            if (p[j + 1] == '*') {
                dp[i][j] = dp[i][j + 2] || (first && dp[i + 1][j]);
            } else {
                dp[i][j] = first && dp[i + 1][j + 1];
            }
        }
    }
    bool result = dp[0][0];
    free(dp);
    return result;
}
