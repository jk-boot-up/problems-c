#include "coin_change.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

#define UNKNOWN (-2)

static int solve(const int *coins, int n, int a, int *memo) {
    if (a == 0) return 0;
    if (memo[a] != UNKNOWN) return memo[a];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (coins[i] > a) continue;
        int sub = solve(coins, n, a - coins[i], memo);
        if (sub >= 0) best = imin(best, sub + 1);
    }
    return memo[a] = best == INT_MAX ? -1 : best;
}

int coin_change(const int *coins, int n, int amount) {
    int *memo = xmalloc((size_t)(amount + 1) * sizeof *memo);
    for (int a = 0; a <= amount; a++) memo[a] = UNKNOWN;
    int result = solve(coins, n, amount, memo);
    free(memo);
    return result;
}
