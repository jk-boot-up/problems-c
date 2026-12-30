#include "delete_operation_two_strings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int (*deletions)[n + 1] = xmalloc(((size_t)m + 1) * sizeof *deletions); /* for the first i and j letters */
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) deletions[i][j] = i + j;
            else if (word1[i - 1] == word2[j - 1]) deletions[i][j] = deletions[i - 1][j - 1];
            else deletions[i][j] = 1 + imin(deletions[i - 1][j], deletions[i][j - 1]);
        }
    }
    int result = deletions[m][n];
    free(deletions);
    return result;
}
