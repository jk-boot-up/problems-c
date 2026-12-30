//// h
/* A jump goes 1 to k places forward. Returns the largest sum of the visited numbers on the way from the first to the last. */
int max_result(const int *nums, int n, int k);
//// v1
int max_result(const int *nums, int n, int k) {
    int *score = xmalloc((size_t)n * sizeof *score);
    score[0] = nums[0];
    for (int i = 1; i < n; i++) {
        int best = INT_MIN;
        for (int j = imax(0, i - k); j < i; j++) best = imax(best, score[j]);
        score[i] = nums[i] + best;
    }
    int result = score[n - 1];
    free(score);
    return result;
}
//// v2
int max_result(const int *nums, int n, int k) {
    Heap best = {0}; /* scores with their index, the largest on top */
    long long score = nums[0];
    heap_push(&best, -score, 0, 0);
    for (int i = 1; i < n; i++) {
        while (heap_top(&best).value < i - k) heap_pop(&best); /* too far away */
        score = nums[i] - heap_top(&best).key;
        heap_push(&best, -score, 0, i);
    }
    heap_free(&best);
    return (int)score;
}
//// v3
int max_result(const int *nums, int n, int k) {
    int *score = xmalloc((size_t)n * sizeof *score), *best = xmalloc((size_t)n * sizeof *best), head = 0, tail = 0;
    for (int i = 0; i < n; i++) {
        if (head < tail && best[head] < i - k) head++;
        score[i] = nums[i] + (head < tail ? score[best[head]] : 0);
        while (head < tail && score[best[tail - 1]] <= score[i]) tail--;
        best[tail++] = i;
    }
    int result = score[n - 1];
    free(score);
    free(best);
    return result;
}
//// sub
scores; the deque holds up to `k` indices. => scores, and an array with room for all indices; the deque holds up to `k` of them at a time.
//// test
TEST(examples) {
    CHECK_INT(7, max_result(INTS(1, -1, -2, 4, -7, 3), 2));
    CHECK_INT(17, max_result(INTS(10, -5, -2, 4, 0, 3), 3));
    CHECK_INT(0, max_result(INTS(1, -5, -20, 4, -1, 3, -6, -3), 2));
    CHECK_INT(-5, max_result(INTS(-5), 9));
}
