//// h
/* Returns the k-th smallest number in the table of all products i * j with i from 1 to m and j from 1 to n. */
int find_kth_number(int m, int n, int k);
//// v1
int find_kth_number(int m, int n, int k) {
    Heap next = {0}; /* the next entry of each row, and the row as value */
    int entry = 0;
    for (int i = 1; i <= m; i++) heap_push(&next, i, 0, i);
    while (k-- > 0) {
        HeapItem e = heap_pop(&next);
        entry = (int)e.key;
        if (e.key + e.value <= e.value * n) heap_push(&next, e.key + e.value, 0, e.value);
    }
    heap_free(&next);
    return entry;
}
//// v2
int find_kth_number(int m, int n, int k) {
    int lo = 1, hi = m * n;
    while (lo < hi) {
        int v = lo + (hi - lo) / 2, count = 0; /* entries up to v */
        for (int i = 1; i <= m; i++) count += imin(v / i, n);
        if (count >= k) hi = v; else lo = v + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_kth_number(3, 3, 5));
    CHECK_INT(6, find_kth_number(2, 3, 6));
    CHECK_INT(1, find_kth_number(1, 1, 1));
    CHECK_INT(126, find_kth_number(42, 34, 401));
}
