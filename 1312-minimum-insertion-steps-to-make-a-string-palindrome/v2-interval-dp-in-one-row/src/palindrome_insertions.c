#include "palindrome_insertions.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_insertions(const char *s) {
    int n = (int)strlen(s), *steps = xcalloc((size_t)n, sizeof *steps);
    for (int i = n - 1; i >= 0; i--) {
        int diagonal = 0; /* steps(i + 1, j - 1) */
        for (int j = i + 1; j < n; j++) {
            int old = steps[j];
            steps[j] = s[i] == s[j] ? diagonal : 1 + imin(old, steps[j - 1]);
            diagonal = old;
        }
    }
    int result = steps[n - 1];
    free(steps);
    return result;
}
