#include "daily_temperatures.h"

#include <stdlib.h>

#include "alloc.h"

void daily_temperatures(const int *temperatures, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* days that still wait for a warmer one */
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        while (size > 0 && temperatures[stack[size - 1]] < temperatures[i]) {
            int j = stack[--size];
            out[j] = i - j;
        }
        stack[size++] = i;
    }
    free(stack);
}
