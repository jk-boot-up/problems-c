#include "shortest_supersequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Returns a copy of the text with one more character. */
static char *extended(const char *text, char c) {
    size_t length = strlen(text);
    char *out = xmalloc(length + 2);
    memcpy(out, text, length);
    out[length] = c;
    out[length + 1] = '\0';
    return out;
}

char *shortest_common_supersequence(const char *str1, const char *str2) {
    int m = (int)strlen(str2);
    char **row = xmalloc(((size_t)m + 1) * sizeof *row); /* the results for a prefix of str1 and each prefix of str2 */
    for (int j = 0; j <= m; j++) row[j] = copy_mem(str2, j);
    for (int i = 1; str1[i - 1]; i++) {
        char *diagonal = row[0], a = str1[i - 1];
        row[0] = copy_mem(str1, i);
        for (int j = 1; j <= m; j++) {
            char *above = row[j], b = str2[j - 1];
            if (a == b) row[j] = extended(diagonal, a);
            else row[j] = strlen(above) <= strlen(row[j - 1]) ? extended(above, a) : extended(row[j - 1], b);
            free(diagonal);
            diagonal = above;
        }
        free(diagonal);
    }
    char *result = row[m];
    for (int j = 0; j < m; j++) free(row[j]);
    free(row);
    return result;
}
