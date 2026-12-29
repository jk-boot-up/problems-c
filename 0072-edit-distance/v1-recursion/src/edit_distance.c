#include "edit_distance.h"

#include <string.h>

#include "util.h"

/* Distance between the first i letters of a and the first j letters of b. */
static int distance(const char *a, int i, const char *b, int j) {
    if (i == 0 || j == 0) return i + j;
    if (a[i - 1] == b[j - 1]) return distance(a, i - 1, b, j - 1);
    int delete = distance(a, i - 1, b, j), insert = distance(a, i, b, j - 1), replace = distance(a, i - 1, b, j - 1);
    return 1 + imin(replace, imin(delete, insert));
}

int min_distance(const char *word1, const char *word2) {
    return distance(word1, (int)strlen(word1), word2, (int)strlen(word2));
}
