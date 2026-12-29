#include "shopping_offers.h"

#include <stdbool.h>

#include "hash_map.h"
#include "util.h"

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
