//// h
/*
 * Each person is {height, k}: k people of at least this height stand in front. Writes the people to queue in the only order
 * that fits; it has room for n of them.
 */
void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]);
//// v1
/* From tall to small; for equal heights, the smaller k first. */
static int tall_first(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(&q[0], &p[0]) : cmp_int(&p[1], &q[1]);
}

void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, people, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, tall_first);
    for (int i = 0; i < n; i++) {
        int at = sorted[i][1];
        memmove(queue + at + 1, queue + at, (size_t)(i - at) * sizeof *queue);
        memcpy(queue[at], sorted[i], sizeof *queue);
    }
    free(sorted);
}
//// v2
/* From small to tall; for equal heights, the larger k first. */
static int small_first(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(&p[0], &q[0]) : cmp_int(&q[1], &p[1]);
}

void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    bool *taken = xcalloc((size_t)n, sizeof *taken);
    memcpy(sorted, people, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, small_first);
    for (int i = 0; i < n; i++) {
        int place = 0;
        for (int skip = sorted[i][1]; skip > 0 || taken[place]; place++) skip -= !taken[place];
        taken[place] = true;
        memcpy(queue[place], sorted[i], sizeof *queue);
    }
    free(sorted);
    free(taken);
}
//// test
TEST(examples) {
    int queue[6][2];
    reconstruct_queue(ROWS(2, {7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}), queue);
    CHECK_GRID(queue, 5, 0, 7, 0, 5, 2, 6, 1, 4, 4, 7, 1);
    reconstruct_queue(ROWS(2, {6, 0}, {5, 0}, {4, 0}, {3, 2}, {2, 2}, {1, 4}), queue);
    CHECK_GRID(queue, 4, 0, 5, 0, 2, 2, 3, 2, 1, 4, 6, 0);
}
