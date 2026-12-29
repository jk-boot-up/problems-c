#include "common_elements.h"

/* Returns how many of the numbers in a occur in b. */
static int found(const int *a, int m, const int *b, int n) {
    int count = 0;
    for (int i = 0; i < m; i++) {
        int j = 0;
        while (j < n && b[j] != a[i]) j++;
        count += j < n;
    }
    return count;
}

void find_intersection_values(const int *nums1, int m, const int *nums2, int n, int out[2]) {
    out[0] = found(nums1, m, nums2, n);
    out[1] = found(nums2, n, nums1, m);
}
