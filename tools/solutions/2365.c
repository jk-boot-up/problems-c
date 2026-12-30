//// h
/*
 * Does one task a day in the given order. Between two tasks of the same type there must be at least space days. Returns the
 * day on which the last task is done.
 */
long long task_scheduler_ii(const int *tasks, int n, int space);
//// v1
long long task_scheduler_ii(const int *tasks, int n, int space) {
    long long *day = xmalloc((size_t)n * sizeof *day);
    for (int i = 0; i < n; i++) {
        day[i] = i == 0 ? 1 : day[i - 1] + 1;
        for (int j = i - 1; j >= imax(0, i - space); j--) {
            if (tasks[j] != tasks[i]) continue;
            day[i] = lmax(day[i], day[j] + space + 1);
            break;
        }
    }
    long long result = day[n - 1];
    free(day);
    return result;
}
//// v2
long long task_scheduler_ii(const int *tasks, int n, int space) {
    HashMap last = {0}; /* type -> last day */
    long long day = 0;
    for (int i = 0; i < n; i++) {
        long long *before = map_at(&last, tasks[i]); /* 0 if there was none */
        day++;
        if (*before > 0) day = lmax(day, *before + space + 1);
        *before = day;
    }
    map_free(&last);
    return day;
}
//// test
TEST(examples) {
    CHECK_INT(9, task_scheduler_ii(INTS(1, 2, 1, 2, 3, 1), 3));
    CHECK_INT(6, task_scheduler_ii(INTS(5, 8, 8, 5), 2));
    CHECK_INT(3, task_scheduler_ii(INTS(1, 2, 3), 1));
    CHECK_INT(7, task_scheduler_ii(INTS(4, 4, 4), 2));
}
