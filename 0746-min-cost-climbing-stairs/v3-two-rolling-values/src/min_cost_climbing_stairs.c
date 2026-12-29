#include "min_cost_climbing_stairs.h"

#include "util.h"

int min_cost_climbing_stairs(const int *cost, int n) {
    int a = 0, b = 0; /* lowest price of standing on step i-2 and i-1 */
    for (int i = 2; i <= n; i++) {
        int c = imin(b + cost[i - 1], a + cost[i - 2]);
        a = b;
        b = c;
    }
    return b;
}
