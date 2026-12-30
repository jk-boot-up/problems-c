#include "maximum_mex.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int find_smallest_integer(const int *nums, int n, int value) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int mex = 0;
    for (;; mex++) {
        int i = 0;
        while (i < n && (used[i] || (nums[i] - mex) % value != 0)) i++;
        if (i == n) break;
        used[i] = true;
    }
    free(used);
    return mex;
}
