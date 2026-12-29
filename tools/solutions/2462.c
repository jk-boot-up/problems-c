//// h
/*
 * Hires k of the n workers one after the other: each time the cheapest one of the first and the last `candidates` workers
 * who are left, the one further ahead if two cost the same. Returns the sum of their costs.
 */
long long total_cost(const int *costs, int n, int k, int candidates);
//// v1
long long total_cost(const int *costs, int n, int k, int candidates) {
    int *workers = copy_ints(costs, n);
    long long total = 0;
    for (; k > 0; k--, n--) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            bool candidate = i < candidates || i >= n - candidates;
            if (candidate && workers[i] < workers[best]) best = i;
        }
        total += workers[best];
        memmove(workers + best, workers + best + 1, (size_t)(n - best - 1) * sizeof *workers);
    }
    free(workers);
    return total;
}
//// v2
long long total_cost(const int *costs, int n, int k, int candidates) {
    Heap left = {0}, right = {0};
    int lo = 0, hi = n - 1;
    long long total = 0;
    for (int session = 0; session < k; session++) {
        while (left.len < candidates && lo <= hi) heap_push(&left, costs[lo++], 0, 0);
        while (right.len < candidates && lo <= hi) heap_push(&right, costs[hi--], 0, 0);
        bool from_left = right.len == 0 || (left.len > 0 && heap_top(&left).key <= heap_top(&right).key);
        total += heap_pop(from_left ? &left : &right).key;
    }
    heap_free(&left);
    heap_free(&right);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(11, total_cost(INTS(17, 12, 10, 2, 7, 2, 11, 20, 8), 3, 4));
    CHECK_INT(4, total_cost(INTS(1, 2, 4, 1), 3, 3));
}
