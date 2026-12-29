//// h
/* The two heaviest stones are smashed until at most one is left: only their difference remains. Returns the last weight, or 0. */
int last_stone_weight(const int *stones, int n);
//// v1
int last_stone_weight(const int *stones, int n) {
    int *list = copy_ints(stones, n);
    while (n > 1) {
        sort_ints(list, n);
        int rest = list[n - 1] - list[n - 2];
        n -= 2;
        if (rest > 0) list[n++] = rest;
    }
    int last = n == 0 ? 0 : list[0];
    free(list);
    return last;
}
//// v2
int last_stone_weight(const int *stones, int n) {
    Heap heap = {0}; /* negated weights, so the heaviest stone is on top */
    for (int i = 0; i < n; i++) heap_push(&heap, -stones[i], 0, 0);
    while (heap.len > 1) {
        long long y = heap_pop(&heap).key, x = heap_pop(&heap).key;
        if (y < x) heap_push(&heap, y - x, 0, 0);
    }
    int last = heap.len == 0 ? 0 : (int)-heap_top(&heap).key;
    heap_free(&heap);
    return last;
}
//// test
TEST(examples) {
    CHECK_INT(1, last_stone_weight(INTS(2, 7, 4, 1, 8, 1)));
    CHECK_INT(1, last_stone_weight(INTS(1)));
    CHECK_INT(0, last_stone_weight(INTS(3, 3)));
}
