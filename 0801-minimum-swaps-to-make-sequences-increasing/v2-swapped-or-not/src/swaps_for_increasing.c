#include "swaps_for_increasing.h"

#include "util.h"

int min_swap(const int *nums1, const int *nums2, int n) {
    int keep = 0, swap = 1; /* fewest swaps up to here if the last pair is not swapped, and if it is */
    for (int i = 1; i < n; i++) {
        int next_keep = n, next_swap = n;
        if (nums1[i] > nums1[i - 1] && nums2[i] > nums2[i - 1]) {
            next_keep = keep;
            next_swap = swap + 1;
        }
        if (nums1[i] > nums2[i - 1] && nums2[i] > nums1[i - 1]) {
            next_keep = imin(next_keep, swap);
            next_swap = imin(next_swap, keep + 1);
        }
        keep = next_keep;
        swap = next_swap;
    }
    return imin(keep, swap);
}
