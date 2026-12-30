#include "wiggle_subsequence.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int wiggle_max_length(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *up = xmalloc(size), *down = xmalloc(size), best = 1; /* longest one that ends at i with a step up or down */
    for (int i = 0; i < n; i++) {
        up[i] = down[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) up[i] = imax(up[i], down[j] + 1);
            if (nums[j] > nums[i]) down[i] = imax(down[i], up[j] + 1);
        }
        best = imax(best, imax(up[i], down[i]));
    }
    free(up);
    free(down);
    return best;
}
