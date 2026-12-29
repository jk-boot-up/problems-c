#include "non_overlapping_palindromes.h"

#include <stdbool.h>
#include <string.h>

/* Returns whether the letters i to j are a palindrome that does not start in front of open. */
static bool fits(const char *s, int i, int j, int open) {
    if (i < open) return false;
    while (i < j && s[i] == s[j]) i++, j--;
    return i >= j;
}

int max_palindromes(const char *s, int k) {
    int n = (int)strlen(s), count = 0, open = 0; /* the letters from open on are not used yet */
    for (int end = k; end <= n; end++) {
        if (!fits(s, end - k, end - 1, open) && !fits(s, end - k - 1, end - 1, open)) continue;
        count++;
        open = end;
    }
    return count;
}
