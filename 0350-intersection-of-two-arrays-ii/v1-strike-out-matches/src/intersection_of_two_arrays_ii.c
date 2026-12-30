#include "intersection_of_two_arrays_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    bool *used = xcalloc((size_t)n2, sizeof *used);
    Vec out = {0};
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            if (used[j] || nums2[j] != nums1[i]) continue;
            used[j] = true;
            vec_push(&out, nums1[i]);
            break;
        }
    }
    free(used);
    return out;
}
