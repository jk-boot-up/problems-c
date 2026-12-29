#include "min_deletions_balanced.h"

#include <string.h>

#include "util.h"

int minimum_deletions(const char *s) {
    int n = (int)strlen(s), best = n;
    for (int k = 0; k <= n; k++) { /* the first k letters become a, the others b */
        int wrong = 0;
        for (int i = 0; i < n; i++) wrong += s[i] == (i < k ? 'b' : 'a');
        best = imin(best, wrong);
    }
    return best;
}
