//// h
/* Returns the n-th number (1 <= n <= 1690) of the ascending sequence of numbers with no prime factors except 2, 3 and 5. */
int nth_ugly_number(int n);
//// v1
int nth_ugly_number(int n) {
    Heap heap = {0};
    HashMap queued = {0};
    heap_push(&heap, 1, 0, 0);
    map_add(&queued, 1);
    long long x = 1;
    for (int k = 0; k < n; k++) {
        x = heap_pop(&heap).key;
        for (int f = 2; f <= 5; f += f == 2 ? 1 : 2) { /* 2, 3, 5 */
            if (map_add(&queued, x * f)) heap_push(&heap, x * f, 0, 0);
        }
    }
    heap_free(&heap);
    map_free(&queued);
    return (int)x;
}
//// v2
int nth_ugly_number(int n) {
    long long *ugly = xmalloc((size_t)n * sizeof *ugly);
    int i2 = 0, i3 = 0, i5 = 0;
    ugly[0] = 1;
    for (int k = 1; k < n; k++) {
        long long a = ugly[i2] * 2, b = ugly[i3] * 3, c = ugly[i5] * 5, next = lmin(a, lmin(b, c));
        ugly[k] = next;
        if (next == a) i2++;
        if (next == b) i3++;
        if (next == c) i5++;
    }
    int result = (int)ugly[n - 1];
    free(ugly);
    return result;
}
//// test
TEST(nth) {
    CHECK_INT(1, nth_ugly_number(1));
    CHECK_INT(2, nth_ugly_number(2));
    CHECK_INT(8, nth_ugly_number(7));
    CHECK_INT(12, nth_ugly_number(10));
    CHECK_INT(15, nth_ugly_number(11));
    CHECK_INT(2123366400, nth_ugly_number(1690));
}
