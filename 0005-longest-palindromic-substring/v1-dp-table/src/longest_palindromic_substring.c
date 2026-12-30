#include "longest_palindromic_substring.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *longest_palindrome(const char *s) {
    int n = (int)strlen(s), best_start = 0, best_len = 1;
    bool (*pal)[n] = xcalloc((size_t)n, sizeof *pal); /* pal[i][j]: s[i..j] is a palindrome */
    for (int len = 1; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            pal[i][j] = s[i] == s[j] && (len < 3 || pal[i + 1][j - 1]);
            if (pal[i][j] && len > best_len) {
                best_len = len;
                best_start = i;
            }
        }
    }
    free(pal);
    return copy_mem(s + best_start, best_len);
}
