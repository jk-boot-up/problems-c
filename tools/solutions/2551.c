//// h
/*
 * The marbles, in their order, are split into k bags; a bag costs the weights of its first and last marble. Returns the
 * difference between the largest and the smallest total cost.
 */
long long put_marbles(const int *weights, int n, int k);
//// v1
/* Returns the largest cost with every weight multiplied by sign. */
static long long best(const int *weights, int n, int k, int sign) {
    const long long none = LLONG_MIN / 2;
    size_t size = ((size_t)n + 1) * sizeof(long long);
    long long *prev = xmalloc(size), *next = xmalloc(size); /* prev[j]: the first j marbles in b - 1 bags */
    for (int j = 0; j <= n; j++) prev[j] = j == 0 ? 0 : none;
    for (int b = 1; b <= k; b++) {
        for (int j = 0; j <= n; j++) {
            next[j] = none;
            for (int i = b - 1; i < j; i++) {
                next[j] = lmax(next[j], prev[i] + (long long)sign * ((long long)weights[i] + weights[j - 1]));
            }
        }
        long long *t = prev;
        prev = next;
        next = t;
    }
    long long result = prev[n];
    free(prev);
    free(next);
    return result;
}

long long put_marbles(const int *weights, int n, int k) {
    return best(weights, n, k, 1) + best(weights, n, k, -1);
}
//// v2
long long put_marbles(const int *weights, int n, int k) {
    int cuts = n - 1;
    long long *cost = xmalloc((size_t)n * sizeof *cost), difference = 0;
    for (int i = 0; i < cuts; i++) cost[i] = (long long)weights[i] + weights[i + 1];
    qsort(cost, (size_t)cuts, sizeof *cost, cmp_ll);
    for (int i = 0; i < k - 1; i++) difference += cost[cuts - 1 - i] - cost[i];
    free(cost);
    return difference;
}
//// test
TEST(examples) {
    CHECK_INT(4, put_marbles(INTS(1, 3, 5, 1), 2));
    CHECK_INT(0, put_marbles(INTS(1, 3), 2));
    CHECK_INT(0, put_marbles(INTS(5, 6, 7), 1));
    CHECK_INT(3, put_marbles(INTS(1, 4, 2, 5, 2), 3));
}
