//// h
/*
 * One operation adds a number x to the score and replaces it by x / 3, rounded up. Returns the largest score after k
 * operations. The array may be changed.
 */
long long max_k_elements(int *nums, int n, int k);
//// v1
long long max_k_elements(int *nums, int n, int k) {
    long long score = 0;
    while (k-- > 0) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[best]) best = i;
        }
        score += nums[best];
        nums[best] = (nums[best] + 2) / 3;
    }
    return score;
}
//// v2
long long max_k_elements(int *nums, int n, int k) {
    Heap heap = {0}; /* negative numbers, so the largest one is on top */
    for (int i = 0; i < n; i++) heap_push(&heap, -nums[i], 0, 0);
    long long score = 0;
    while (k-- > 0) {
        long long x = -heap_pop(&heap).key;
        score += x;
        heap_push(&heap, -((x + 2) / 3), 0, 0);
    }
    heap_free(&heap);
    return score;
}
//// test
TEST(examples) {
    CHECK_INT(50, max_k_elements(INTS(10, 10, 10, 10, 10), 5));
    CHECK_INT(17, max_k_elements(INTS(1, 10, 3, 3, 3), 3));
    CHECK_INT(7, max_k_elements(INTS(4), 3));
}
