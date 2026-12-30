//// h
/*
 * Course i (1 to n) takes time[i - 1] months; a relation {a, b} says that a must be finished before b starts. Returns the
 * months until all are finished if any number of courses can run at once.
 */
int minimum_time(int n, int (*relations)[2], int count, const int *time);
//// v1
/* Returns when course c ends; finish holds the known results. */
static int finish_of(const Vec *needs, const int *time, int *finish, int c) {
    if (finish[c] > 0) return finish[c];
    int start = 0;
    for (int i = 0; i < needs[c].len; i++) start = imax(start, finish_of(needs, time, finish, needs[c].data[i]));
    return finish[c] = start + time[c];
}

int minimum_time(int n, int (*relations)[2], int count, const int *time) {
    Vec *needs = xcalloc((size_t)n, sizeof *needs);
    int *finish = xcalloc((size_t)n, sizeof *finish), months = 0;
    for (int i = 0; i < count; i++) vec_push(&needs[relations[i][1] - 1], relations[i][0] - 1);
    for (int i = 0; i < n; i++) months = imax(months, finish_of(needs, time, finish, i));
    for (int i = 0; i < n; i++) vec_free(&needs[i]);
    free(needs);
    free(finish);
    return months;
}
//// v2
int minimum_time(int n, int (*relations)[2], int count, const int *time) {
    size_t size = (size_t)n;
    Vec *next = xcalloc(size, sizeof *next);
    int *waiting = xcalloc(size, sizeof *waiting), *start = xcalloc(size, sizeof *start);
    int *ready = xmalloc(size * sizeof *ready), head = 0, tail = 0, months = 0;
    for (int i = 0; i < count; i++) {
        vec_push(&next[relations[i][0] - 1], relations[i][1] - 1);
        waiting[relations[i][1] - 1]++;
    }
    for (int i = 0; i < n; i++) {
        if (waiting[i] == 0) ready[tail++] = i;
    }
    while (head < tail) {
        int c = ready[head++], end = start[c] + time[c];
        months = imax(months, end);
        for (int i = 0; i < next[c].len; i++) {
            int d = next[c].data[i];
            start[d] = imax(start[d], end);
            if (--waiting[d] == 0) ready[tail++] = d;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&next[i]);
    free(next);
    free(waiting);
    free(start);
    free(ready);
    return months;
}
//// test
TEST(examples) {
    CHECK_INT(8, minimum_time(3, ROWS(2, {1, 3}, {2, 3}), (int[]){3, 2, 5}));
    CHECK_INT(12, minimum_time(5, ROWS(2, {1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}), (int[]){1, 2, 3, 4, 5}));
    CHECK_INT(7, minimum_time(1, NULL, 0, (int[]){7}));
}
