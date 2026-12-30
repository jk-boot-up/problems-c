//// h
/* Returns the n-th number of the ascending sequence of 1 and all numbers whose prime factors are all in primes. */
int nth_super_ugly_number(int n, const int *primes, int count);
//// v1
int nth_super_ugly_number(int n, const int *primes, int count) {
    Heap heap = {0};
    heap_push(&heap, 1, 0, 0);
    while (true) {
        long long smallest = heap_pop(&heap).key;
        while (heap.len > 0 && heap_top(&heap).key == smallest) heap_pop(&heap);
        if (--n == 0) {
            heap_free(&heap);
            return (int)smallest;
        }
        for (int i = 0; i < count; i++) heap_push(&heap, smallest * primes[i], 0, 0);
    }
}
//// v2
int nth_super_ugly_number(int n, const int *primes, int count) {
    long long *ugly = xmalloc((size_t)n * sizeof *ugly);
    int *at = xcalloc((size_t)count, sizeof *at); /* at[j] = place whose multiple with prime j comes next */
    ugly[0] = 1;
    for (int i = 1; i < n; i++) {
        long long next = LLONG_MAX;
        for (int j = 0; j < count; j++) next = lmin(next, ugly[at[j]] * primes[j]);
        ugly[i] = next;
        for (int j = 0; j < count; j++) {
            if (ugly[at[j]] * primes[j] == next) at[j]++;
        }
    }
    int result = (int)ugly[n - 1];
    free(ugly);
    free(at);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(32, nth_super_ugly_number(12, INTS(2, 7, 13, 19)));
    CHECK_INT(1, nth_super_ugly_number(1, INTS(2, 3, 5)));
    CHECK_INT(12, nth_super_ugly_number(10, INTS(2, 3, 5)));
    CHECK_INT(1024, nth_super_ugly_number(11, INTS(2)));
}
