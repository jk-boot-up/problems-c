//// h
/* Returns the k values that occur most often, in any order. The caller frees them. */
Vec top_k_frequent(const int *nums, int n, int k);
//// v1
Vec top_k_frequent(const int *nums, int n, int k) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    Heap heap = {0}; /* the k most frequent values so far, the rarest of them on top */
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        heap_push(&heap, e->value, 0, e->key);
        if (heap.len > k) heap_pop(&heap);
    }
    Vec out = {0};
    while (heap.len > 0) vec_push(&out, (int)heap_pop(&heap).value);
    heap_free(&heap);
    map_free(&count);
    return out;
}
//// v2
Vec top_k_frequent(const int *nums, int n, int k) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    Vec *bucket = xcalloc((size_t)n + 1, sizeof *bucket); /* bucket[f] = the values that occur f times */
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        vec_push(&bucket[e->value], (int)e->key);
    }
    Vec out = {0};
    for (int f = n; f > 0; f--) {
        for (int i = 0; i < bucket[f].len && out.len < k; i++) vec_push(&out, bucket[f].data[i]);
        vec_free(&bucket[f]);
    }
    free(bucket);
    map_free(&count);
    return out;
}
//// test
static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[1,2]", sorted(top_k_frequent(INTS(1, 1, 1, 2, 2, 3), 2)));
    CHECK_VEC("[1]", sorted(top_k_frequent(INTS(1), 1)));
}

TEST(negatives) {
    CHECK_VEC("[-1,2]", sorted(top_k_frequent(INTS(4, -1, -1, 2, -1, 2, 3), 2)));
}
