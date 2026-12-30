//// h
/*
 * Each pair {a, b} says that a has more money than b. Writes to answer[i], for each of the n people, the one with the
 * smallest quiet value among i and all who certainly have more money.
 */
void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer);
//// v1
void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer) {
    Vec *below = xcalloc((size_t)n, sizeof *below);
    int *waiting = xcalloc((size_t)n, sizeof *waiting), *ready = xmalloc((size_t)n * sizeof *ready), head = 0, tail = 0;
    for (int i = 0; i < count; i++) {
        vec_push(&below[richer[i][0]], richer[i][1]);
        waiting[richer[i][1]]++;
    }
    for (int i = 0; i < n; i++) {
        answer[i] = i;
        if (waiting[i] == 0) ready[tail++] = i;
    }
    while (head < tail) {
        int x = ready[head++];
        for (int i = 0; i < below[x].len; i++) {
            int y = below[x].data[i];
            if (quiet[answer[x]] < quiet[answer[y]]) answer[y] = answer[x];
            if (--waiting[y] == 0) ready[tail++] = y;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&below[i]);
    free(below);
    free(waiting);
    free(ready);
}
//// v2
static int find(const Vec *above, const int *quiet, int *answer, int x) {
    if (answer[x] >= 0) return answer[x];
    answer[x] = x;
    for (int i = 0; i < above[x].len; i++) {
        int candidate = find(above, quiet, answer, above[x].data[i]);
        if (quiet[candidate] < quiet[answer[x]]) answer[x] = candidate;
    }
    return answer[x];
}

void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer) {
    Vec *above = xcalloc((size_t)n, sizeof *above);
    for (int i = 0; i < count; i++) vec_push(&above[richer[i][1]], richer[i][0]);
    for (int i = 0; i < n; i++) answer[i] = -1;
    for (int i = 0; i < n; i++) find(above, quiet, answer, i);
    for (int i = 0; i < n; i++) vec_free(&above[i]);
    free(above);
}
//// test
TEST(examples) {
    int answer[8];
    loud_and_rich(ROWS(2, {1, 0}, {2, 1}, {3, 1}, {3, 7}, {4, 3}, {5, 3}, {6, 3}), INTS(3, 2, 5, 4, 6, 1, 7, 0), answer);
    CHECK_ARR(answer, 8, 5, 5, 2, 5, 4, 5, 6, 7);
    loud_and_rich(NULL, 0, INTS(0), answer);
    CHECK_ARR(answer, 1, 0);
    loud_and_rich(ROWS(2, {0, 1}, {1, 2}), INTS(0, 1, 2), answer);
    CHECK_ARR(answer, 3, 0, 0, 0);
}
