//// h
/*
 * price[i] is the price of one piece of item i (n <= 6), needs[i] how many are wanted (up to 10). Each of the count offers
 * lists the number of pieces of each item and then its price. Returns the lowest price for exactly the needs.
 */
int shopping_offers(const int *price, int n, int count, int special[count][n + 1], const int *needs);
//// v1
enum { ITEMS = 6 };

/* Returns the lowest price for the needs with the offers from index first on. */
static int buy(const int *price, int n, int count, int special[count][n + 1], const int *needs, int first) {
    int best = 0;
    for (int i = 0; i < n; i++) best += needs[i] * price[i];
    for (int k = first; k < count; k++) {
        int rest[ITEMS];
        bool fits = true;
        for (int i = 0; i < n; i++) {
            rest[i] = needs[i] - special[k][i];
            fits &= rest[i] >= 0;
        }
        if (fits) best = imin(best, special[k][n] + buy(price, n, count, special, rest, k));
    }
    return best;
}

int shopping_offers(const int *price, int n, int count, int special[count][n + 1], const int *needs) {
    return buy(price, n, count, special, needs, 0);
}
//// v2
enum { ITEMS = 6 };

static int cheapest(HashMap *memo, const int *price, int n, int count, int special[count][n + 1], const int *needs) {
    int key = 0, best = 0;
    for (int i = 0; i < n; i++) {
        key = 11 * key + needs[i];
        best += needs[i] * price[i];
    }
    const long long *known = map_find(memo, key);
    if (known) return (int)*known;
    for (int k = 0; k < count; k++) {
        int rest[ITEMS];
        bool fits = true;
        for (int i = 0; i < n; i++) {
            rest[i] = needs[i] - special[k][i];
            fits &= rest[i] >= 0;
        }
        if (fits) best = imin(best, special[k][n] + cheapest(memo, price, n, count, special, rest));
    }
    map_put(memo, key, best);
    return best;
}

int shopping_offers(const int *price, int n, int count, int special[count][n + 1], const int *needs) {
    HashMap memo = {0};
    int result = cheapest(&memo, price, n, count, special, needs);
    map_free(&memo);
    return result;
}
//// sub
so store the results in a map with the list as key. => so store the results in a map; the needs as digits in base 11 form the key.
//// test
TEST(examples) {
    int a[][3] = {{3, 0, 5}, {1, 2, 10}}, b[][4] = {{1, 1, 0, 4}, {2, 2, 1, 9}}, c[][2] = {{2, 9}};
    CHECK_INT(14, shopping_offers((int[]){2, 5}, 2, 2, a, (int[]){3, 2}));
    CHECK_INT(11, shopping_offers((int[]){2, 3, 4}, 3, 2, b, (int[]){1, 2, 1}));
    CHECK_INT(6, shopping_offers((int[]){3}, 1, 1, c, (int[]){2}));
}
