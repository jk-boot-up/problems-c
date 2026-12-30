#include "kth_product.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long kth_smallest_product(const int *nums1, int m, const int *nums2, int n, long long k) {
    size_t size = (size_t)m * (size_t)n;
    long long *products = xmalloc(size * sizeof *products), *next = products;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) *next++ = (long long)nums1[i] * nums2[j];
    }
    qsort(products, size, sizeof *products, cmp_ll);
    long long result = products[k - 1];
    free(products);
    return result;
}
