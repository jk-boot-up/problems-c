#include "median_of_two_sorted_arrays.h"

double find_median_sorted_arrays(const int *nums1, int n1, const int *nums2, int n2) {
    int total = n1 + n2, i = 0, j = 0, prev = 0, cur = 0;
    for (int k = 0; k <= total / 2; k++) {
        prev = cur;
        if (j >= n2 || (i < n1 && nums1[i] <= nums2[j])) cur = nums1[i++];
        else cur = nums2[j++];
    }
    return total % 2 == 1 ? cur : (prev + (double)cur) / 2;
}
