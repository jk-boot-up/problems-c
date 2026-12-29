#include "intersection_of_two_arrays_ii.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    int *a = copy_ints(nums1, n1), *b = copy_ints(nums2, n2);
    sort_ints(a, n1);
    sort_ints(b, n2);
    Vec out = {0};
    for (int i = 0, j = 0; i < n1 && j < n2;) {
        int x = a[i], y = b[j];
        if (x == y) vec_push(&out, x);
        if (x <= y) i++;
        if (x >= y) j++;
    }
    free(a);
    free(b);
    return out;
}
