#include "merge_sorted_array.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

void merge(int *nums1, int m, const int *nums2, int n) {
    memcpy(nums1 + m, nums2, (size_t)n * sizeof *nums1);
    sort_ints(nums1, m + n);
}
