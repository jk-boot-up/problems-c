#include "reverse_pairs.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Sorts a[from] to a[to - 1] and returns the pairs in it. */
static int sort(int *a, int *buffer, int from, int to) {
    if (to - from < 2) return 0;
    int mid = from + (to - from) / 2;
    int pairs = sort(a, buffer, from, mid) + sort(a, buffer, mid, to);
    for (int i = from, j = mid; i < mid; i++) {
        while (j < to && a[i] > 2LL * a[j]) j++;
        pairs += j - mid;
    }
    for (int k = from, i = from, j = mid; k < to; k++) buffer[k] = j == to || (i < mid && a[i] <= a[j]) ? a[i++] : a[j++];
    memcpy(a + from, buffer + from, (size_t)(to - from) * sizeof *a);
    return pairs;
}

int reverse_pairs(const int *nums, int n) {
    int *a = copy_ints(nums, n), *buffer = xmalloc((size_t)n * sizeof *buffer);
    int pairs = sort(a, buffer, 0, n);
    free(a);
    free(buffer);
    return pairs;
}
