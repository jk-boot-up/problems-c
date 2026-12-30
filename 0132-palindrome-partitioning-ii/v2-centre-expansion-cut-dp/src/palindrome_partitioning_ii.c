#include "palindrome_partitioning_ii.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int min_cut(const char *s) {
    int n = (int)strlen(s);
    int *cuts = xmalloc((size_t)(n + 1) * sizeof *cuts); /* cuts[i]: fewest for the first i letters */
    for (int i = 0; i <= n; i++) cuts[i] = i - 1;
    for (int middle = 0; middle < n; middle++) {
        for (int even = 0; even <= 1; even++) { /* the middle is one letter or a pair */
            for (int l = middle, r = middle + even; l >= 0 && r < n && s[l] == s[r]; l--, r++) {
                cuts[r + 1] = imin(cuts[r + 1], cuts[l] + 1);
            }
        }
    }
    int result = cuts[n];
    free(cuts);
    return result;
}
