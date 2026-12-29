#include "median_of_two_sorted_arrays.h"

#include <limits.h>
#include <stdbool.h>

#include "util.h"

double find_median_sorted_arrays(const int *nums1, int n1, const int *nums2, int n2) {
    if (n1 > n2) return find_median_sorted_arrays(nums2, n2, nums1, n1); /* search in the shorter array */
    int half = (n1 + n2 + 1) / 2, lo = 0, hi = n1;
    while (true) {
        int i = lo + (hi - lo) / 2, j = half - i; /* i and j values belong to the left half */
        int a_left = i == 0 ? INT_MIN : nums1[i - 1], a_right = i == n1 ? INT_MAX : nums1[i];
        int b_left = j == 0 ? INT_MIN : nums2[j - 1], b_right = j == n2 ? INT_MAX : nums2[j];
        if (a_left > b_right) {
            hi = i - 1;
        } else if (b_left > a_right) {
            lo = i + 1;
        } else {
            int left_max = imax(a_left, b_left);
            if ((n1 + n2) % 2 == 1) return left_max;
            return (left_max + (double)imin(a_right, b_right)) / 2;
        }
    }
}
