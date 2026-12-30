#include "repeated_substring_pattern.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool repeated_substring_pattern(const char *s) {
    int n = (int)strlen(s);
    int *lps = xcalloc((size_t)n, sizeof *lps); /* longest border of each beginning */
    for (int i = 1, len = 0; i < n;) {
        if (s[i] == s[len]) lps[i++] = ++len;
        else if (len > 0) len = lps[len - 1];
        else lps[i++] = 0;
    }
    int border = lps[n - 1];
    free(lps);
    return border > 0 && n % (n - border) == 0;
}
