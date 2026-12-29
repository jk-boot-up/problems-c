//// h
/* Writes k of the numbers with the largest possible sum to out, in the order they have in nums. */
void max_subsequence(const int *nums, int n, int k, int *out);
//// v1
void max_subsequence(const int *nums, int n, int k, int *out) {
    int *list = copy_ints(nums, n);
    while (n > k) {
        int smallest = 0;
        for (int i = 1; i < n; i++) {
            if (list[i] < list[smallest]) smallest = i;
        }
        memmove(list + smallest, list + smallest + 1, (size_t)(--n - smallest) * sizeof *list);
    }
    memcpy(out, list, (size_t)k * sizeof *out);
    free(list);
}
//// v2
void max_subsequence(const int *nums, int n, int k, int *out) {
    Heap heap = {0}; /* numbers with their index, the smallest number on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, nums[i], 0, i);
        if (heap.len > k) heap_pop(&heap);
    }
    for (int i = 0; i < k; i++) out[i] = (int)heap_pop(&heap).value;
    sort_ints(out, k);
    for (int i = 0; i < k; i++) out[i] = nums[out[i]];
    heap_free(&heap);
}
//// test
static void check(int sum, const int *nums, int n, int k) {
    int out[4], at = 0, total = 0;
    max_subsequence(nums, n, k, out);
    for (int i = 0; i < n; i++) {
        if (at < k && out[at] == nums[i]) total += out[at++];
    }
    CHECK_INT(k, at);
    CHECK_INT(sum, total);
}

TEST(examples) {
    check(6, INTS(2, 1, 3, 3), 2);
    check(6, INTS(-1, -2, 3, 4), 3);
    check(7, INTS(3, 4, 3, 3), 2);
    check(-1, INTS(-1), 1);
}
