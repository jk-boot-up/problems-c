//// h
/*
 * Every number of nums1 also occurs in nums2, and no number occurs twice. Writes to out[i] the first number behind nums1[i]
 * in nums2 that is larger, or -1.
 */
void next_greater_element(const int *nums1, int n1, const int *nums2, int n2, int *out);
//// v1
void next_greater_element(const int *nums1, int n1, const int *nums2, int n2, int *out) {
    for (int i = 0; i < n1; i++) {
        int j = 0;
        while (nums2[j] != nums1[i]) j++;
        while (j < n2 && nums2[j] <= nums1[i]) j++;
        out[i] = j < n2 ? nums2[j] : -1;
    }
}
//// v2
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
//// test
TEST(examples) {
    int out[3];
    next_greater_element(INTS(4, 1, 2), INTS(1, 3, 4, 2), out);
    CHECK_ARR(out, 3, -1, 3, -1);
    next_greater_element(INTS(2, 4), INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 2, 3, -1);
}
