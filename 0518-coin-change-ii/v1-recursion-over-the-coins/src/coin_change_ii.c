#include "coin_change_ii.h"

static int count(const int *coins, int n, int i, int left) {
    if (left == 0) return 1;
    if (left < 0 || i == n) return 0;
    return count(coins, n, i, left - coins[i]) + count(coins, n, i + 1, left);
}

int change(int amount, const int *coins, int n) {
    return count(coins, n, 0, amount);
}
