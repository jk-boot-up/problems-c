//// h
/*
 * From the numbers 1 to n, every second one is removed, beginning with the first; the next round goes from right to left,
 * and so on. Returns the last number that is left.
 */
int last_remaining(int n);
//// v1
int last_remaining(int n) {
    int *list = xmalloc((size_t)n * sizeof *list), *next = xmalloc((size_t)n * sizeof *next);
    for (int i = 0; i < n; i++) list[i] = i + 1;
    for (int count = n; count > 1;) {
        count /= 2;
        /* written in reverse, so the next round starts on the left again */
        for (int i = 0; i < count; i++) next[count - 1 - i] = list[2 * i + 1];
        int *old = list;
        list = next;
        next = old;
    }
    int last = list[0];
    free(list);
    free(next);
    return last;
}
//// v2
int last_remaining(int n) {
    int first = 1, step = 1;
    bool from_left = true;
    for (int count = n; count > 1; count /= 2) {
        if (from_left || count % 2 == 1) first += step;
        step *= 2;
        from_left = !from_left;
    }
    return first;
}
//// test
TEST(examples) {
    CHECK_INT(6, last_remaining(9));
    CHECK_INT(1, last_remaining(1));
    CHECK_INT(8, last_remaining(10));
    CHECK_INT(54, last_remaining(100));
}
