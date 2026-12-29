#include "four_sum_ii.h"

int four_sum_count(const int *nums1, const int *nums2, const int *nums3, const int *nums4, int n) {
    int count = 0;
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                for (int d = 0; d < n; d++) count += nums1[a] + nums2[b] + nums3[c] + nums4[d] == 0;
            }
        }
    }
    return count;
}
