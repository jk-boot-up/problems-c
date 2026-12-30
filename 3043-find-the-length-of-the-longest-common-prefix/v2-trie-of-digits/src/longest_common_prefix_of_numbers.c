#include "longest_common_prefix_of_numbers.h"

#include <stdio.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_common_prefix(const int *arr1, int m, const int *arr2, int n) {
    int (*next)[10] = xcalloc(10 * (size_t)m + 1, sizeof *next), size = 1, best = 0; /* node 0 is the root, 0 no child */
    char digits[12];
    for (int i = 0; i < m; i++) {
        int at = 0;
        snprintf(digits, sizeof digits, "%d", arr1[i]);
        for (const char *c = digits; *c; c++) {
            int *child = &next[at][*c - '0'];
            if (*child == 0) *child = size++;
            at = *child;
        }
    }
    for (int i = 0; i < n; i++) {
        int depth = 0;
        snprintf(digits, sizeof digits, "%d", arr2[i]);
        for (int at = 0; digits[depth] && (at = next[at][digits[depth] - '0']) != 0;) depth++;
        best = imax(best, depth);
    }
    free(next);
    return best;
}
