#include "max_dot_product.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_dot_product(const int *nums1, int m, const int *nums2, int n) {
    int *best = xmalloc(((size_t)n + 1) * sizeof *best); /* for each prefix of nums2 */
    for (int j = 0; j <= n; j++) best[j] = INT_MIN;
    for (int i = 0; i < m; i++) {
        int diagonal = INT_MIN;
        for (int j = 1; j <= n; j++) {
            int above = best[j], paired = nums1[i] * nums2[j - 1] + imax(0, diagonal);
            best[j] = imax(paired, imax(above, best[j - 1]));
            diagonal = above;
        }
    }
    int result = best[n];
    free(best);
    return result;
}
