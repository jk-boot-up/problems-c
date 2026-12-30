#include "longest_duplicate_substring.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *longest_dup_substring(const char *s) {
    int n = (int)strlen(s), best = 0, start = 0;
    int *same = xcalloc((size_t)n + 1, sizeof *same); /* same[j]: equal letters from i and from j on */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            same[j] = s[i] == s[j] ? same[j + 1] + 1 : 0;
            if (same[j] <= best) continue;
            best = same[j];
            start = i;
        }
    }
    free(same);
    return copy_mem(s + start, best);
}
