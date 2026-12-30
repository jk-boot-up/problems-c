#include "tribonacci.h"

#include <stdlib.h>

#include "alloc.h"

static int value(int n, int *memo) {
    if (n < 2) return n;
    if (n == 2) return 1;
    if (memo[n] == 0) memo[n] = value(n - 1, memo) + value(n - 2, memo) + value(n - 3, memo);
    return memo[n];
}

int tribonacci(int n) {
    int *memo = xcalloc((size_t)n + 1, sizeof *memo);
    int result = value(n, memo);
    free(memo);
    return result;
}
