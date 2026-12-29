#include "longest_common_subsequence.h"

#include <string.h>

#include "util.h"

/* The answer for the first i characters of a and the first j characters of b. */
static int longest(const char *a, int i, const char *b, int j) {
    if (i == 0 || j == 0) return 0;
    if (a[i - 1] == b[j - 1]) return longest(a, i - 1, b, j - 1) + 1;
    return imax(longest(a, i - 1, b, j), longest(a, i, b, j - 1));
}

int longest_common_subsequence(const char *text1, const char *text2) {
    return longest(text1, (int)strlen(text1), text2, (int)strlen(text2));
}
