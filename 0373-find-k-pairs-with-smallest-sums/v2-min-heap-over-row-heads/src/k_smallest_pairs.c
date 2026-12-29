#include "k_smallest_pairs.h"

#include "heap.h"
#include "util.h"
#include "vec.h"

Vec2 k_smallest_pairs(const int *nums1, int n1, const int *nums2, int n2, int k) {
    Heap heap = {0}; /* the sum, then the row and the column of a pair */
    for (int i = 0; i < imin(k, n1); i++) heap_push(&heap, (long long)nums1[i] + nums2[0], i, 0);
    Vec2 out = {0};
    while (out.len < k && heap.len > 0) {
        HeapItem p = heap_pop(&heap);
        int i = (int)p.key2, j = (int)p.value;
        vec2_push(&out, vec_copy((int[]){nums1[i], nums2[j]}, 2));
        if (j + 1 < n2) heap_push(&heap, (long long)nums1[i] + nums2[j + 1], i, j + 1);
    }
    heap_free(&heap);
    return out;
}
