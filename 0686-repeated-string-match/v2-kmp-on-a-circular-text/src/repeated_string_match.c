#include "repeated_string_match.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int repeated_string_match(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b), result = -1;
    int *border = xcalloc((size_t)m, sizeof *border); /* longest start of b that is also an end, up to each index */
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && b[i] != b[k]) k = border[k - 1];
        if (b[i] == b[k]) k++;
        border[i] = k;
    }
    for (int i = 0, k = 0; i - k < n && result < 0; i++) { /* k: matched part of b */
        char c = a[i % n];
        while (k > 0 && c != b[k]) k = border[k - 1];
        if (c == b[k]) k++;
        if (k == m) result = i / n + 1;
    }
    free(border);
    return result;
}
