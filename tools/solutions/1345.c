//// h
/*
 * A jump leads to a neighbouring index or to any index with an equal value. Returns the fewest jumps from the first to the
 * last index.
 */
int min_jumps(const int *arr, int n);
//// v1
int min_jumps(const int *arr, int n) {
    int *steps = xmalloc((size_t)n * sizeof *steps), *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    for (int i = 0; i < n; i++) steps[i] = -1; /* not seen */
    steps[0] = 0;
    queue[tail++] = 0;
    while (steps[n - 1] < 0) {
        int i = queue[head++];
        for (int j = 0; j < n; j++) {
            if (steps[j] >= 0 || (arr[j] != arr[i] && abs(i - j) != 1)) continue;
            steps[j] = steps[i] + 1;
            queue[tail++] = j;
        }
    }
    int result = steps[n - 1];
    free(steps);
    free(queue);
    return result;
}
//// v2
typedef struct {
    int *steps, *queue, tail, n;
} Search;

static void visit(Search *s, int j, int steps) {
    if (j < 0 || j == s->n || s->steps[j] >= 0) return;
    s->steps[j] = steps;
    s->queue[s->tail++] = j;
}

int min_jumps(const int *arr, int n) {
    HashMap first = {0};                          /* value -> first index with it, until the group is used */
    int *next = xmalloc((size_t)n * sizeof *next); /* next index with the same value, or -1 */
    Search s = {xmalloc((size_t)n * sizeof(int)), xmalloc((size_t)n * sizeof(int)), 0, n};
    for (int i = n - 1; i >= 0; i--) {
        next[i] = (int)map_get(&first, arr[i], -1);
        map_put(&first, arr[i], i);
        s.steps[i] = -1; /* not seen */
    }
    visit(&s, 0, 0);
    for (int head = 0; s.steps[n - 1] < 0; head++) {
        int i = s.queue[head], steps = s.steps[i] + 1;
        for (int j = (int)map_get(&first, arr[i], -1); j >= 0; j = next[j]) visit(&s, j, steps);
        map_remove(&first, arr[i]);
        visit(&s, i + 1, steps);
        visit(&s, i - 1, steps);
    }
    int result = s.steps[n - 1];
    map_free(&first);
    free(next);
    free(s.steps);
    free(s.queue);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_jumps(INTS(100, -23, -23, 404, 100, 23, 23, 23, 3, 404)));
    CHECK_INT(0, min_jumps(INTS(7)));
    CHECK_INT(1, min_jumps(INTS(7, 6, 9, 6, 9, 6, 9, 7)));
    CHECK_INT(2, min_jumps(INTS(6, 1, 9)));
    CHECK_INT(3, min_jumps(INTS(11, 22, 7, 7, 7, 7, 7, 7, 7, 22, 13)));
}
