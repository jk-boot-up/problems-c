#include "longest_subarray_after_deleting.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_subarray(const int *nums, int n) {
    int best = 0;
    int *before = xcalloc((size_t)n + 1, sizeof *before); /* before[i] = ones that end just before i */
    int *behind = xcalloc((size_t)n + 1, sizeof *behind); /* behind[i] = ones that begin at i */
    for (int i = 0; i < n; i++) before[i + 1] = nums[i] == 1 ? before[i] + 1 : 0;
    for (int i = n - 1; i >= 0; i--) behind[i] = nums[i] == 1 ? behind[i + 1] + 1 : 0;
    for (int i = 0; i < n; i++) best = imax(best, before[i] + behind[i + 1]);
    free(before);
    free(behind);
    return best;
}
