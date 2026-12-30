#include "pattern132.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool find132pattern(const int *nums, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0;
    long long third = LLONG_MIN; /* the best "2" that has a larger number in front */
    bool found = false;
    for (int i = n - 1; i >= 0 && !found; i--) {
        found = nums[i] < third;
        while (size > 0 && stack[size - 1] < nums[i]) third = stack[--size];
        stack[size++] = nums[i];
    }
    free(stack);
    return found;
}
