#include "intersection_of_two_arrays.h"

#include <stdbool.h>

#include "vec.h"

static bool contains(const int *a, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (a[i] == x) return true;
    }
    return false;
}

Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    Vec out = {0};
    for (int i = 0; i < n1; i++) {
        if (!contains(out.data, out.len, nums1[i]) && contains(nums2, n2, nums1[i])) vec_push(&out, nums1[i]);
    }
    return out;
}
