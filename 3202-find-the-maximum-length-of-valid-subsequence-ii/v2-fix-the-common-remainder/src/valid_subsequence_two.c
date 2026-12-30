#include "valid_subsequence_two.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int maximum_length(const int *nums, int n, int k) {
    int *best = xmalloc((size_t)k * sizeof *best), longest = 0; /* longest subsequence by its last remainder */
    for (int r = 0; r < k; r++) {
        memset(best, 0, (size_t)k * sizeof *best);
        for (int i = 0; i < n; i++) {
            int x = nums[i] % k;
            best[x] = best[(r - x + k) % k] + 1;
            longest = imax(longest, best[x]);
        }
    }
    free(best);
    return longest;
}
