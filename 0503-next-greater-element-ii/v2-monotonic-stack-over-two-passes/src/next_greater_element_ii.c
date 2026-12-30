#include "next_greater_element_ii.h"

#include <stdlib.h>

#include "alloc.h"

void next_greater_elements(const int *nums, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* indices that still wait for a larger number */
    for (int i = 0; i < n; i++) out[i] = -1;
    for (int i = 0; i < 2 * n; i++) {
        int x = nums[i % n];
        while (size > 0 && nums[stack[size - 1]] < x) out[stack[--size]] = x;
        if (i < n) stack[size++] = i;
    }
    free(stack);
}
