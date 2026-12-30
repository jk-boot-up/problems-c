//// h
/*
 * Each of the n courses is {duration, last day}; they are taken one after another from day 1 on, and each has to end by its
 * last day. Returns how many can be taken at most.
 */
int schedule_course(int (*courses)[2], int n);
//// v1
static int cmp_deadline(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int schedule_course(int (*courses)[2], int n) {
    int (*by_deadline)[2] = xmalloc((size_t)n * sizeof *by_deadline), most = 0;
    int *finish = xcalloc((size_t)n + 1, sizeof *finish); /* shortest time for each number of courses */
    memcpy(by_deadline, courses, (size_t)n * sizeof *by_deadline);
    qsort(by_deadline, (size_t)n, sizeof *by_deadline, cmp_deadline);
    for (int i = 0; i < n; i++) {
        for (int k = most; k >= 0; k--) {
            int end = finish[k] + by_deadline[i][0];
            if (end > by_deadline[i][1]) continue;
            if (k == most) finish[++most] = end;
            else finish[k + 1] = imin(finish[k + 1], end);
        }
    }
    free(by_deadline);
    free(finish);
    return most;
}
//// v2
static int cmp_deadline(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int schedule_course(int (*courses)[2], int n) {
    int (*by_deadline)[2] = xmalloc((size_t)n * sizeof *by_deadline);
    memcpy(by_deadline, courses, (size_t)n * sizeof *by_deadline);
    qsort(by_deadline, (size_t)n, sizeof *by_deadline, cmp_deadline);
    Heap taken = {0}; /* negative durations, so that the longest is on top */
    long long time = 0;
    for (int i = 0; i < n; i++) {
        heap_push(&taken, -by_deadline[i][0], 0, 0);
        time += by_deadline[i][0];
        if (time > by_deadline[i][1]) time += heap_pop(&taken).key;
    }
    int count = taken.len;
    heap_free(&taken);
    free(by_deadline);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(3, schedule_course(ROWS(2, {100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200})));
    CHECK_INT(1, schedule_course(ROWS(2, {1, 2})));
    CHECK_INT(0, schedule_course(ROWS(2, {3, 2}, {4, 3})));
    CHECK_INT(4, schedule_course(ROWS(2, {5, 5}, {4, 6}, {2, 6}, {1, 8}, {3, 10})));
}
