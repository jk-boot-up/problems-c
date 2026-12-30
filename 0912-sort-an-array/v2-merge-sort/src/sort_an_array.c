#include "sort_an_array.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Sorts a[lo..hi]; buf has room for the whole array. */
static void sort(int *a, int *buf, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    sort(a, buf, lo, mid);
    sort(a, buf, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) buf[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi) buf[k++] = a[j++];
    memcpy(a + lo, buf + lo, (size_t)(hi - lo + 1) * sizeof *a);
}

void sort_array(int *nums, int n) {
    int *buf = xmalloc((size_t)n * sizeof *buf);
    sort(nums, buf, 0, n - 1);
    free(buf);
}
