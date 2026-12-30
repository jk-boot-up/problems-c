#include "advantage_shuffle.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void advantage_count(const int *nums1, const int *nums2, int n, int *out) {
    int *own = copy_ints(nums1, n), (*opponents)[2] = xmalloc((size_t)n * sizeof *opponents); /* {number, index} */
    for (int i = 0; i < n; i++) {
        opponents[i][0] = nums2[i];
        opponents[i][1] = i;
    }
    sort_ints(own, n);
    qsort(opponents, (size_t)n, sizeof *opponents, cmp_first);
    for (int k = n - 1, small = 0, large = n - 1; k >= 0; k--) {
        out[opponents[k][1]] = own[large] > opponents[k][0] ? own[large--] : own[small++];
    }
    free(own);
    free(opponents);
}
