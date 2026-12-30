#include "coin_change.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int coin_change(const int *coins, int n, int amount) {
    int *dp = xmalloc((size_t)(amount + 1) * sizeof *dp);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++) {
        dp[a] = amount + 1; /* impossible so far */
        for (int i = 0; i < n; i++) {
            if (coins[i] <= a) dp[a] = imin(dp[a], dp[a - coins[i]] + 1);
        }
    }
    int result = dp[amount] > amount ? -1 : dp[amount];
    free(dp);
    return result;
}
