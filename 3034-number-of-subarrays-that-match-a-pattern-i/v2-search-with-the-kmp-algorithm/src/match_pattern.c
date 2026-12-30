#include "match_pattern.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int count_matching_subarrays(const int *nums, int n, const int *pattern, int m) {
    int *border = xcalloc((size_t)m, sizeof *border), count = 0; /* longest start that is also an end, up to each index */
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && pattern[i] != pattern[k]) k = border[k - 1];
        if (pattern[i] == pattern[k]) k++;
        border[i] = k;
    }
    for (int i = 1, k = 0; i < n; i++) { /* k: matched part of the pattern */
        int sign = cmp_int(&nums[i], &nums[i - 1]);
        while (k > 0 && (k == m || sign != pattern[k])) k = border[k - 1];
        if (sign == pattern[k]) k++;
        count += k == m;
    }
    free(border);
    return count;
}
