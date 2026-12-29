#include "intersection_of_two_arrays.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    int *a = copy_ints(nums1, n1), *b = copy_ints(nums2, n2);
    sort_ints(a, n1);
    sort_ints(b, n2);
    Vec out = {0};
    for (int i = 0, j = 0; i < n1 && j < n2;) {
        if (a[i] < b[j]) {
            i++;
        } else if (a[i] > b[j]) {
            j++;
        } else {
            if (out.len == 0 || vec_top(&out) != a[i]) vec_push(&out, a[i]);
            i++;
            j++;
        }
    }
    free(a);
    free(b);
    return out;
}
