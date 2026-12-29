#include "next_greater_element_i.h"

#include "hash_map.h"
#include "vec.h"

void next_greater_element(const int *nums1, int n1, const int *nums2, int n2, int *out) {
    HashMap next = {0};
    Vec stack = {0}; /* numbers that still wait for a larger one */
    for (int i = 0; i < n2; i++) {
        while (stack.len > 0 && vec_top(&stack) < nums2[i]) map_put(&next, vec_pop(&stack), nums2[i]);
        vec_push(&stack, nums2[i]);
    }
    for (int i = 0; i < n1; i++) out[i] = (int)map_get(&next, nums1[i], -1);
    map_free(&next);
    vec_free(&stack);
}
