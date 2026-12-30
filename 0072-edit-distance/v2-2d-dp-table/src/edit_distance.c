#include "edit_distance.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int (*d)[n + 1] = xmalloc((size_t)(m + 1) * sizeof *d);
    for (int i = 0; i <= m; i++) d[i][0] = i;
    for (int j = 0; j <= n; j++) d[0][j] = j;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i - 1] == word2[j - 1]) d[i][j] = d[i - 1][j - 1];
            else d[i][j] = 1 + imin(d[i - 1][j - 1], imin(d[i - 1][j], d[i][j - 1]));
        }
    }
    int result = d[m][n];
    free(d);
    return result;
}
