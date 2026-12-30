#include "maximum_path_score.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

int max_sum(const int *nums1, int m, const int *nums2, int n) {
    HashMap place = {0}; /* value -> index in nums2 */
    for (int j = 0; j < n; j++) map_put(&place, nums2[j], j);
    long long *a = xcalloc((size_t)m + 1, sizeof *a), *b = xcalloc((size_t)n + 1, sizeof *b); /* best sum from each index on */
    int j = n - 1;
    for (int i = m - 1; i >= 0; i--) {
        int partner = (int)map_get(&place, nums1[i], -1);
        if (partner < 0) {
            a[i] = nums1[i] + a[i + 1];
            continue;
        }
        for (; j > partner; j--) b[j] = nums2[j] + b[j + 1];
        a[i] = b[partner] = nums1[i] + lmax(a[i + 1], b[partner + 1]);
        j = partner - 1;
    }
    for (; j >= 0; j--) b[j] = nums2[j] + b[j + 1];
    int result = (int)(lmax(a[0], b[0]) % 1000000007);
    map_free(&place);
    free(a);
    free(b);
    return result;
}
