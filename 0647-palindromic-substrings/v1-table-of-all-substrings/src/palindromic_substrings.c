#include "palindromic_substrings.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int count_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    bool (*pal)[n] = xcalloc((size_t)n, sizeof *pal); /* pal[i][j]: s[i..j] is a palindrome */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            pal[i][j] = s[i] == s[j] && (j - i < 3 || pal[i + 1][j - 1]);
            if (pal[i][j]) count++;
        }
    }
    free(pal);
    return count;
}
