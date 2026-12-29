#include "difference_of_two_arrays.h"

#include <stdbool.h>

#include "vec.h"

static bool contains(const int *a, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (a[i] == x) return true;
    }
    return false;
}

static Vec only_in(const int *a, int n, const int *b, int m) {
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (!contains(out.data, out.len, a[i]) && !contains(b, m, a[i])) vec_push(&out, a[i]);
    }
    return out;
}

Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2) {
    Vec2 out = {0};
    vec2_push(&out, only_in(nums1, n1, nums2, n2));
    vec2_push(&out, only_in(nums2, n2, nums1, n1));
    return out;
}
