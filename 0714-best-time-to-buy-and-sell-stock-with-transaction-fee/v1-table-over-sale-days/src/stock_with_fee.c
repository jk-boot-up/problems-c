#include "stock_with_fee.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_profit(const int *prices, int n, int fee) {
    int *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i] = most profit in the first i days */
    for (int i = 1; i <= n; i++) {
        best[i] = best[i - 1];
        for (int j = 0; j < i; j++) best[i] = imax(best[i], best[j] + prices[i - 1] - prices[j] - fee);
    }
    int result = best[n];
    free(best);
    return result;
}
