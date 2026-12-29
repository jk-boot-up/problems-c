#include "distribute_candies.h"

/* Returns the number of ways without a limit. */
static long long ways(long long candies) { return candies < 0 ? 0 : (candies + 2) * (candies + 1) / 2; }

long long distribute_candies(int n, int limit) {
    long long over = limit + 1LL;
    return ways(n) - 3 * ways(n - over) + 3 * ways(n - 2 * over) - ways(n - 3 * over);
}
