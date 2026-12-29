//// h
/* Each letter A to Z is a task of one unit; equal tasks need n units between them. Returns the shortest total time. */
int least_interval(const char *tasks, int n);
//// v1
int least_interval(const char *tasks, int n) {
    int count[26] = {0}, time = 0;
    for (const char *t = tasks; *t; t++) count[*t - 'A']++;
    Heap heap = {0}; /* negated numbers of runs left, so the most frequent task is on top */
    for (int c = 0; c < 26; c++) {
        if (count[c] > 0) heap_push(&heap, -count[c], 0, 0);
    }
    while (heap.len > 0) {
        int left[26], waiting = 0, ran = 0;
        for (; ran <= n && heap.len > 0; ran++) {
            int c = (int)-heap_pop(&heap).key - 1;
            if (c > 0) left[waiting++] = c;
        }
        for (int i = 0; i < waiting; i++) heap_push(&heap, -left[i], 0, 0);
        time += heap.len == 0 ? ran : n + 1;
    }
    heap_free(&heap);
    return time;
}
//// v2
int least_interval(const char *tasks, int n) {
    int count[26] = {0}, max_count = 0, tied = 0;
    for (const char *t = tasks; *t; t++) count[*t - 'A']++;
    for (int c = 0; c < 26; c++) {
        if (count[c] > max_count) {
            max_count = count[c];
            tied = 1;
        } else if (count[c] == max_count) {
            tied++;
        }
    }
    return imax((int)strlen(tasks), (max_count - 1) * (n + 1) + tied);
}
//// test
TEST(examples) {
    CHECK_INT(8, least_interval("AAABBB", 2));
    CHECK_INT(6, least_interval("ACABDB", 1));
    CHECK_INT(10, least_interval("AAABBB", 3));
    CHECK_INT(6, least_interval("AAABBB", 0));
}
