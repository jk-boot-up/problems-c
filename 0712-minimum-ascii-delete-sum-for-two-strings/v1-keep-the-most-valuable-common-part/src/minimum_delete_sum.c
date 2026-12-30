#include "minimum_delete_sum.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int sum(const char *s) {
    int total = 0;
    for (; *s; s++) total += *s;
    return total;
}

int minimum_delete_sum(const char *s1, const char *s2) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    int (*keep)[n + 1] = xcalloc((size_t)m + 1, sizeof *keep); /* most valuable common subsequence of the first i and j letters */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            keep[i][j] = imax(keep[i - 1][j], keep[i][j - 1]);
            if (s1[i - 1] == s2[j - 1]) keep[i][j] = imax(keep[i][j], keep[i - 1][j - 1] + s1[i - 1]);
        }
    }
    int kept = keep[m][n];
    free(keep);
    return sum(s1) + sum(s2) - 2 * kept;
}
