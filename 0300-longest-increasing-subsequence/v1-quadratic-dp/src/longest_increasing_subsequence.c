#include "longest_increasing_subsequence.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int length_of_lis(const int *nums, int n) {
    int best = 0;
    int *len = xmalloc((size_t)n * sizeof *len); /* len[i] = longest one that ends at i */
    for (int i = 0; i < n; i++) {
        len[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) len[i] = imax(len[i], len[j] + 1);
        }
        best = imax(best, len[i]);
    }
    free(len);
    return best;
}
