#include "palindrome_insertions.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_insertions(const char *s) {
    int n = (int)strlen(s);
    int (*common)[n + 1] = xcalloc((size_t)n + 1, sizeof *common); /* for the first i letters of s and j of the reverse */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            common[i][j] = s[i - 1] == s[n - j] ? common[i - 1][j - 1] + 1 : imax(common[i - 1][j], common[i][j - 1]);
        }
    }
    int result = n - common[n][n];
    free(common);
    return result;
}
