//// h
/*
 * Each row {from, to, price} is a flight between two of the n cities. Returns the lowest price from src to dst with at most
 * k stops, or -1.
 */
int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k);
//// v1
static long long cheapest(int (*flights)[3], int count, int city, int dst, int left) {
    if (city == dst) return 0;
    long long best = INT_MAX;
    if (left == 0) return best;
    for (int i = 0; i < count; i++) {
        const int *f = flights[i];
        if (f[0] == city) best = lmin(best, f[2] + cheapest(flights, count, f[1], dst, left - 1));
    }
    return best;
}

int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k) {
    (void)n;
    long long price = cheapest(flights, count, src, dst, k + 1);
    return price >= INT_MAX ? -1 : (int)price;
}
//// v2
int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k) {
    size_t bytes = (size_t)n * sizeof(int);
    int *cost = xmalloc(bytes), *next = xmalloc(bytes);
    for (int i = 0; i < n; i++) cost[i] = INT_MAX;
    cost[src] = 0;
    for (int round = 0; round <= k; round++) { /* every round allows one flight more */
        memcpy(next, cost, bytes);
        for (int i = 0; i < count; i++) {
            const int *f = flights[i];
            if (cost[f[0]] != INT_MAX) next[f[1]] = imin(next[f[1]], cost[f[0]] + f[2]);
        }
        memcpy(cost, next, bytes);
    }
    int result = cost[dst] == INT_MAX ? -1 : cost[dst];
    free(cost);
    free(next);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(700, find_cheapest_price(
        4, ROWS(3, {0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}), 0, 3, 1));
    CHECK_INT(200, find_cheapest_price(3, ROWS(3, {0, 1, 100}, {1, 2, 100}, {0, 2, 500}), 0, 2, 1));
    CHECK_INT(500, find_cheapest_price(3, ROWS(3, {0, 1, 100}, {1, 2, 100}, {0, 2, 500}), 0, 2, 0));
}
