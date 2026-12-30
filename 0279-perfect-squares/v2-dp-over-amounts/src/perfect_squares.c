#include "perfect_squares.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int num_squares(int n) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp);
    for (int i = 1; i <= n; i++) {
        dp[i] = i;
        for (int j = 1; j * j <= i; j++) dp[i] = imin(dp[i], dp[i - j * j] + 1);
    }
    int result = dp[n];
    free(dp);
    return result;
}
