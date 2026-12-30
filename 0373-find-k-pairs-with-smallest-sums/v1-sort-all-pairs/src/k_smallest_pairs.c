#include "k_smallest_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static int by_sum(const void *a, const void *b) {
    const int *p = a, *q = b;
    long long x = (long long)p[0] + p[1], y = (long long)q[0] + q[1];
    return (x > y) - (x < y);
}

Vec2 k_smallest_pairs(const int *nums1, int n1, const int *nums2, int n2, int k) {
    int rows = imin(k, n1), columns = imin(k, n2), count = 0;
    int (*pairs)[2] = xmalloc((size_t)rows * (size_t)columns * sizeof *pairs);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            pairs[count][0] = nums1[i];
            pairs[count++][1] = nums2[j];
        }
    }
    qsort(pairs, (size_t)count, sizeof *pairs, by_sum);
    Vec2 out = {0};
    for (int i = 0; i < imin(k, count); i++) vec2_push(&out, vec_copy(pairs[i], 2));
    free(pairs);
    return out;
}
