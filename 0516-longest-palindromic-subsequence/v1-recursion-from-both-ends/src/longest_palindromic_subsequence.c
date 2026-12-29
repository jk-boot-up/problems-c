#include "longest_palindromic_subsequence.h"

#include <string.h>

#include "util.h"

static int longest(const char *s, int i, int j) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (s[i] == s[j]) return longest(s, i + 1, j - 1) + 2;
    return imax(longest(s, i + 1, j), longest(s, i, j - 1));
}

int longest_palindrome_subseq(const char *s) {
    return longest(s, 0, (int)strlen(s) - 1);
}
