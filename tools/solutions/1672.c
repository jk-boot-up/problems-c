//// h
/* accounts[i][j] is the money of customer i in bank j. Returns the total of the richest customer. */
int maximum_wealth(int m, int n, int accounts[m][n]);
//// v1
int maximum_wealth(int m, int n, int accounts[m][n]) {
    int *wealth = xcalloc((size_t)m, sizeof *wealth), best = 0;
    for (int bank = 0; bank < n; bank++) {
        for (int customer = 0; customer < m; customer++) wealth[customer] += accounts[customer][bank];
    }
    for (int customer = 0; customer < m; customer++) best = imax(best, wealth[customer]);
    free(wealth);
    return best;
}
//// v2
int maximum_wealth(int m, int n, int accounts[m][n]) {
    int best = 0;
    for (int customer = 0; customer < m; customer++) {
        int sum = 0;
        for (int bank = 0; bank < n; bank++) sum += accounts[customer][bank];
        best = imax(best, sum);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, maximum_wealth(GRID(3, {1, 2, 3}, {3, 2, 1})));
    CHECK_INT(10, maximum_wealth(GRID(2, {1, 5}, {7, 3}, {3, 5})));
    CHECK_INT(17, maximum_wealth(GRID(3, {2, 8, 7}, {7, 1, 3}, {1, 9, 5})));
}
