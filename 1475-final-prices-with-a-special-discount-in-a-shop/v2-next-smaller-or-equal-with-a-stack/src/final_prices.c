#include "final_prices.h"

#include <stdlib.h>

#include "alloc.h"

void final_prices(const int *prices, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* indices that still wait for a discount */
    for (int j = 0; j < n; j++) {
        out[j] = prices[j];
        while (size > 0 && prices[stack[size - 1]] >= prices[j]) out[stack[--size]] -= prices[j];
        stack[size++] = j;
    }
    free(stack);
}
