#include "next_greater_element_i.h"

void next_greater_element(const int *nums1, int n1, const int *nums2, int n2, int *out) {
    for (int i = 0; i < n1; i++) {
        int j = 0;
        while (nums2[j] != nums1[i]) j++;
        while (j < n2 && nums2[j] <= nums1[i]) j++;
        out[i] = j < n2 ? nums2[j] : -1;
    }
}
