#include "advantage_shuffle.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

void advantage_count(const int *nums1, const int *nums2, int n, int *out) {
    int *own = copy_ints(nums1, n), size = n; /* the numbers that are left, sorted */
    sort_ints(own, n);
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size; /* search the first number above nums2[i] */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (own[mid] > nums2[i]) hi = mid; else lo = mid + 1;
        }
        int at = lo < size ? lo : 0;
        out[i] = own[at];
        memmove(own + at, own + at + 1, (size_t)(--size - at) * sizeof *own);
    }
    free(own);
}
