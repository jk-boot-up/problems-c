//// h
/*
 * A ball costs as much as there are balls of its color left (inventory[i] of each of the n colors at first). Returns the
 * largest sum for the given number of orders, modulo 1,000,000,007.
 */
int max_profit(const int *inventory, int n, int orders);
//// v1
int max_profit(const int *inventory, int n, int orders) {
    Heap piles = {0}; /* the largest on top */
    for (int i = 0; i < n; i++) heap_push(&piles, -inventory[i], 0, 0);
    long long total = 0;
    for (; orders > 0; orders--) {
        long long price = -heap_pop(&piles).key;
        total += price;
        if (price > 1) heap_push(&piles, -(price - 1), 0, 0);
    }
    heap_free(&piles);
    return (int)(total % 1000000007);
}
//// v2
#define MOD 1000000007LL

int max_profit(const int *inventory, int n, int orders) {
    long long lo = 1, hi = 1; /* search the lowest price down to which all balls can be sold */
    for (int i = 0; i < n; i++) hi = lmax(hi, inventory[i] + 1LL);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, count = 0;
        for (int i = 0; i < n; i++) count += lmax(0, inventory[i] - mid + 1);
        if (count <= orders) hi = mid; else lo = mid + 1;
    }
    long long total = 0, left = orders;
    for (int i = 0; i < n; i++) {
        long long x = inventory[i];
        if (x < lo) continue;
        left -= x - lo + 1;
        total = (total + (x + lo) * (x - lo + 1) / 2) % MOD;
    }
    return (int)((total + left * (lo - 1)) % MOD); /* the rest costs one less */
}
//// v3
#define MOD 1000000007LL

int max_profit(const int *inventory, int n, int orders) {
    int *sorted = copy_ints(inventory, n);
    sort_ints(sorted, n);
    long long total = 0, left = orders;
    for (int i = n - 1; left > 0; i--) {
        long long width = n - i, high = sorted[i], low = i > 0 ? sorted[i - 1] : 0;
        long long levels = lmin(high - low, left / width), bottom = high - levels;
        total = (total + (high + bottom + 1) * levels / 2 % MOD * width) % MOD;
        left -= levels * width;
        if (bottom > low) { /* not enough orders for another full level */
            total = (total + bottom * left) % MOD;
            left = 0;
        }
    }
    free(sorted);
    return (int)total;
}
//// test
TEST(examples) {
    CHECK_INT(14, max_profit(INTS(2, 5), 4));
    CHECK_INT(19, max_profit(INTS(3, 5), 6));
    CHECK_INT(110, max_profit(INTS(2, 8, 4, 10, 6), 20));
    CHECK_INT(496500, max_profit(INTS(1000000), 1000000));
}
