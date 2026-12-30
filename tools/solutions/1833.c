//// h
/* Returns how many of the n ice cream bars can be bought with the coins. */
int max_ice_cream(const int *costs, int n, int coins);
//// v1
int max_ice_cream(const int *costs, int n, int coins) {
    int *sorted = copy_ints(costs, n), bars = 0;
    sort_ints(sorted, n);
    while (bars < n && sorted[bars] <= coins) coins -= sorted[bars++];
    free(sorted);
    return bars;
}
//// v2
int max_ice_cream(const int *costs, int n, int coins) {
    int highest = 0, bars = 0;
    for (int i = 0; i < n; i++) highest = imax(highest, costs[i]);
    int *count = xcalloc((size_t)highest + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[costs[i]]++;
    for (int price = 1; price <= highest && price <= coins; price++) {
        int buy = imin(count[price], coins / price);
        bars += buy;
        coins -= buy * price;
    }
    free(count);
    return bars;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_ice_cream(INTS(1, 3, 2, 4, 1), 7));
    CHECK_INT(0, max_ice_cream(INTS(10, 6, 8, 7, 7, 8), 5));
    CHECK_INT(6, max_ice_cream(INTS(1, 6, 3, 1, 2, 5), 20));
}
