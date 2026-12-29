#include "common_elements.h"

#include <stdbool.h>

void find_intersection_values(const int *nums1, int m, const int *nums2, int n, int out[2]) {
    bool in1[101] = {false}, in2[101] = {false};
    for (int i = 0; i < m; i++) in1[nums1[i]] = true;
    for (int j = 0; j < n; j++) in2[nums2[j]] = true;
    out[0] = out[1] = 0;
    for (int i = 0; i < m; i++) out[0] += in2[nums1[i]];
    for (int j = 0; j < n; j++) out[1] += in1[nums2[j]];
}
