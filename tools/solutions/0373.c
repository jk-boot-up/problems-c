//// h
/* Returns the k pairs (one value of each sorted array) with the smallest sums. The caller frees them. */
Vec2 k_smallest_pairs(const int *nums1, int n1, const int *nums2, int n2, int k);
//// v1
static int by_sum(const void *a, const void *b) {
    const int *p = a, *q = b;
    long long x = (long long)p[0] + p[1], y = (long long)q[0] + q[1];
    return (x > y) - (x < y);
}

Vec2 k_smallest_pairs(const int *nums1, int n1, const int *nums2, int n2, int k) {
    int rows = imin(k, n1), columns = imin(k, n2), count = 0;
    int (*pairs)[2] = xmalloc((size_t)rows * (size_t)columns * sizeof *pairs);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            pairs[count][0] = nums1[i];
            pairs[count++][1] = nums2[j];
        }
    }
    qsort(pairs, (size_t)count, sizeof *pairs, by_sum);
    Vec2 out = {0};
    for (int i = 0; i < imin(k, count); i++) vec2_push(&out, vec_copy(pairs[i], 2));
    free(pairs);
    return out;
}
//// v2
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
//// test
TEST(example1) {
    CHECK_VEC2("[[1,2],[1,4],[1,6]]", k_smallest_pairs(INTS(1, 7, 11), INTS(2, 4, 6), 3));
}

TEST(sums_only) {
    Vec2 out = k_smallest_pairs(INTS(1, 1, 2), INTS(1, 2, 3), 2);
    CHECK_INT(2, out.len);
    for (int i = 0; i < out.len; i++) CHECK_INT(2, out.data[i].data[0] + out.data[i].data[1]);
    vec2_free(&out);
}

TEST(all_pairs) {
    Vec2 out = k_smallest_pairs(INTS(1, 2), INTS(3, 4), 4);
    CHECK_INT(4, out.len);
    vec2_free(&out);
}
