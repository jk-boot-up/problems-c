#include "min_deletions_balanced.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int minimum_deletions(const char *s) {
    int n = (int)strlen(s), before = 0, *after = xcalloc((size_t)n + 1, sizeof *after); /* after[i]: a's from i on */
    for (int i = n - 1; i >= 0; i--) after[i] = after[i + 1] + (s[i] == 'a');
    int best = after[0];
    for (int k = 1; k <= n; k++) {
        before += s[k - 1] == 'b';
        best = imin(best, before + after[k]);
    }
    free(after);
    return best;
}
