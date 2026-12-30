#include "longest_palindromic_subsequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int longest_palindrome_subseq(const char *s) {
    int n = (int)strlen(s);
    int (*dp)[n] = xcalloc((size_t)n, sizeof *dp); /* dp[i][j] = the answer for s[i..j] */
    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; j++) {
            dp[i][j] = s[i] == s[j] ? dp[i + 1][j - 1] + 2 : imax(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    int result = dp[0][n - 1];
    free(dp);
    return result;
}
