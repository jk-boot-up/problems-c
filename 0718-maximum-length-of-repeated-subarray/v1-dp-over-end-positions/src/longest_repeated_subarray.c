#include "longest_repeated_subarray.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_length(const int *nums1, int m, const int *nums2, int n) {
    int *length = xcalloc((size_t)n + 1, sizeof *length), best = 0; /* length[j + 1] belongs to nums2[j] */
    for (int i = 0; i < m; i++) {
        for (int j = n - 1; j >= 0; j--) {
            length[j + 1] = nums1[i] == nums2[j] ? length[j] + 1 : 0;
            best = imax(best, length[j + 1]);
        }
    }
    free(length);
    return best;
}
