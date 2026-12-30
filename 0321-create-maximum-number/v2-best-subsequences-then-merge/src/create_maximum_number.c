#include "create_maximum_number.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Writes the largest subsequence of the given size to out. */
static void largest(const int *a, int n, int size, int *out) {
    int top = 0, spare = n - size;
    for (int i = 0; i < n; i++) {
        while (top > 0 && spare > 0 && out[top - 1] < a[i]) {
            top--;
            spare--;
        }
        if (top < size) out[top++] = a[i];
        else spare--;
    }
}

/* Returns whether a with m digits is not smaller than b with n digits; at the first difference, a missing digit loses. */
static bool greater(const int *a, int m, const int *b, int n) {
    while (m > 0 && n > 0 && *a == *b) {
        a++, m--;
        b++, n--;
    }
    return n == 0 || (m > 0 && *a > *b);
}

void max_number(const int *nums1, int m, const int *nums2, int n, int k, int *out) {
    size_t size = (size_t)k * sizeof(int);
    int *a = xmalloc(size), *b = xmalloc(size), *merged = xmalloc(size);
    memset(out, 0, size);
    for (int from1 = imax(0, k - n); from1 <= imin(k, m); from1++) {
        int from2 = k - from1;
        largest(nums1, m, from1, a);
        largest(nums2, n, from2, b);
        for (int x = 0, i = 0, j = 0; x < k; x++) {
            merged[x] = greater(a + i, from1 - i, b + j, from2 - j) ? a[i++] : b[j++];
        }
        if (greater(merged, k, out, k)) memcpy(out, merged, size);
    }
    free(a);
    free(b);
    free(merged);
}
