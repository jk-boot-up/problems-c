#include "shopping_offers.h"

#include <stdbool.h>

#include "util.h"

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
