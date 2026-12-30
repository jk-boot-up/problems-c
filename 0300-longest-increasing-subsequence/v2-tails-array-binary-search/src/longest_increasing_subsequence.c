#include "longest_increasing_subsequence.h"

#include <stdlib.h>

#include "alloc.h"

int length_of_lis(const int *nums, int n) {
    int *tails = xmalloc((size_t)n * sizeof *tails); /* tails[k] = smallest end of a subsequence of length k + 1 */
    int size = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] < nums[i]) lo = mid + 1; else hi = mid;
        }
        tails[lo] = nums[i];
        if (lo == size) size++;
    }
    free(tails);
    return size;
}
