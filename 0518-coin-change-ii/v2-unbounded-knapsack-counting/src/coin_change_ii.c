#include "coin_change_ii.h"

#include <stdlib.h>

#include "alloc.h"

int change(int amount, const int *coins, int n) {
    /* Unsigned: counts that do not matter for the answer may overflow, which is only allowed for unsigned types. */
    unsigned *ways = xcalloc((size_t)amount + 1, sizeof *ways);
    ways[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int a = coins[i]; a <= amount; a++) ways[a] += ways[a - coins[i]];
    }
    int result = (int)ways[amount];
    free(ways);
    return result;
}
