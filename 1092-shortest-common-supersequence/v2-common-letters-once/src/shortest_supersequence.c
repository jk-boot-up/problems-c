#include "shortest_supersequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *shortest_common_supersequence(const char *str1, const char *str2) {
    int m = (int)strlen(str1), n = (int)strlen(str2);
    int (*lcs)[n + 1] = xcalloc((size_t)m + 1, sizeof *lcs); /* longest common subsequence of each pair of prefixes */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            lcs[i][j] = str1[i - 1] == str2[j - 1] ? lcs[i - 1][j - 1] + 1 : imax(lcs[i - 1][j], lcs[i][j - 1]);
        }
    }
    int at = m + n - lcs[m][n]; /* the result is written from the end */
    char *out = xmalloc((size_t)at + 1);
    out[at] = '\0';
    for (int i = m, j = n; at > 0;) {
        if (i > 0 && j > 0 && str1[i - 1] == str2[j - 1]) {
            out[--at] = str1[--i];
            j--;
        } else if (j == 0 || (i > 0 && lcs[i - 1][j] >= lcs[i][j - 1])) {
            out[--at] = str1[--i];
        } else {
            out[--at] = str2[--j];
        }
    }
    free(lcs);
    return out;
}
