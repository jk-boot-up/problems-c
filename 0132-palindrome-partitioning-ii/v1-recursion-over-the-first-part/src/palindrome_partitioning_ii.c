#include "palindrome_partitioning_ii.h"

#include <limits.h>
#include <stdbool.h>
#include <string.h>

#include "util.h"

static bool is_palindrome(const char *s, int i, int j) {
    while (i < j) {
        if (s[i++] != s[j--]) return false;
    }
    return true;
}

int min_cut(const char *s) {
    int n = (int)strlen(s), best = INT_MAX;
    if (is_palindrome(s, 0, n - 1)) return 0;
    for (int end = 0; end < n - 1; end++) {
        if (is_palindrome(s, 0, end)) best = imin(best, 1 + min_cut(s + end + 1));
    }
    return best;
}
