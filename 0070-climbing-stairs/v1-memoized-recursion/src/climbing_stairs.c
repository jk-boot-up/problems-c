#include "climbing_stairs.h"

#include <stdlib.h>

#include "alloc.h"

static int ways(int n, int *memo) {
    if (n <= 1) return 1;
    if (memo[n] == 0) memo[n] = ways(n - 1, memo) + ways(n - 2, memo);
    return memo[n];
}

int climb_stairs(int n) {
    int *memo = xcalloc((size_t)n + 1, sizeof *memo);
    int result = ways(n, memo);
    free(memo);
    return result;
}
