#include "dice_rolls_target_sum.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

static int count(int k, int target, int dice, int rest, int memo[][target + 1]) {
    if (rest < 0) return 0;
    if (dice == 0) return rest == 0;
    if (memo[dice][rest] >= 0) return memo[dice][rest];
    int ways = 0;
    for (int face = 1; face <= k; face++) ways = (ways + count(k, target, dice - 1, rest - face, memo)) % MOD;
    return memo[dice][rest] = ways;
}

int num_rolls_to_target(int n, int k, int target) {
    int (*memo)[target + 1] = xmalloc((size_t)(n + 1) * sizeof *memo);
    for (int d = 0; d <= n; d++) {
        for (int s = 0; s <= target; s++) memo[d][s] = -1; /* not computed yet */
    }
    int result = count(k, target, n, target, memo);
    free(memo);
    return result;
}
