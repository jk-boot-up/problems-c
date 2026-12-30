#include "non_overlapping_palindromes.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_palindromes(const char *s, int k) {
    int n = (int)strlen(s), *best = xcalloc((size_t)n + 1, sizeof *best); /* best[j]: for the first j letters */
    bool (*palindrome)[n] = xcalloc((size_t)n, sizeof *palindrome);
    for (int j = 0; j < n; j++) {
        best[j + 1] = best[j];
        for (int i = j; i >= 0; i--) {
            palindrome[i][j] = s[i] == s[j] && (j - i < 2 || palindrome[i + 1][j - 1]);
            if (palindrome[i][j] && j - i + 1 >= k) best[j + 1] = imax(best[j + 1], best[i] + 1);
        }
    }
    int result = best[n];
    free(best);
    free(palindrome);
    return result;
}
