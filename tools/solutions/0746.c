//// h
/* Leaving step i costs cost[i] and leads one or two steps up. Returns the lowest price from step 0 or 1 to the top. */
int min_cost_climbing_stairs(const int *cost, int n);
//// v1
static int reach(const int *cost, int step) {
    if (step < 2) return 0;
    return imin(reach(cost, step - 1) + cost[step - 1], reach(cost, step - 2) + cost[step - 2]);
}

int min_cost_climbing_stairs(const int *cost, int n) {
    return reach(cost, n);
}
//// v2
int min_cost_climbing_stairs(const int *cost, int n) {
    int *reach = xcalloc((size_t)n + 1, sizeof *reach); /* reach[i] = lowest price of standing on step i */
    for (int i = 2; i <= n; i++) {
        reach[i] = imin(reach[i - 1] + cost[i - 1], reach[i - 2] + cost[i - 2]);
    }
    int result = reach[n];
    free(reach);
    return result;
}
//// v3
int min_cost_climbing_stairs(const int *cost, int n) {
    int a = 0, b = 0; /* lowest price of standing on step i-2 and i-1 */
    for (int i = 2; i <= n; i++) {
        int c = imin(b + cost[i - 1], a + cost[i - 2]);
        a = b;
        b = c;
    }
    return b;
}
//// test
TEST(examples) {
    CHECK_INT(15, min_cost_climbing_stairs(INTS(10, 15, 20)));
    CHECK_INT(6, min_cost_climbing_stairs(INTS(1, 100, 1, 1, 1, 100, 1, 1, 100, 1)));
}
