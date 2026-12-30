//// h
/* Returns the maximum of every k neighbouring values (1 <= k <= n). The caller frees them. */
Vec max_sliding_window(const int *nums, int n, int k);
//// v1
Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    for (int start = 0; start + k <= n; start++) {
        int best = nums[start];
        for (int i = start + 1; i < start + k; i++) best = imax(best, nums[i]);
        vec_push(&out, best);
    }
    return out;
}
//// v2
Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    Heap heap = {0}; /* negated value -> its index, so the largest value is on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, -(long long)nums[i], 0, i);
        while (heap_top(&heap).value <= i - k) heap_pop(&heap); /* it has left the window */
        if (i >= k - 1) vec_push(&out, nums[heap_top(&heap).value]);
    }
    heap_free(&heap);
    return out;
}
//// v3
Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    int *deque = xmalloc((size_t)n * sizeof *deque); /* indices, their values falling from front to back */
    int front = 0, back = 0;
    for (int i = 0; i < n; i++) {
        while (back > front && nums[deque[back - 1]] <= nums[i]) back--;
        deque[back++] = i;
        if (deque[front] <= i - k) front++;
        if (i >= k - 1) vec_push(&out, nums[deque[front]]);
    }
    free(deque);
    return out;
}
//// test
TEST(example) {
    CHECK_VEC("[3,3,5,5,6,7]", max_sliding_window(INTS(1, 3, -1, -3, 5, 3, 6, 7), 3));
}

TEST(k_one) {
    CHECK_VEC("[1]", max_sliding_window(INTS(1), 1));
}

TEST(decreasing) {
    CHECK_VEC("[5,4,3]", max_sliding_window(INTS(5, 4, 3, 2, 1), 3));
}
