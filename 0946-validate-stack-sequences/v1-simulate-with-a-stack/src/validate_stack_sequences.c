#include "validate_stack_sequences.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool validate_stack_sequences(int *pushed, const int *popped, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, next = 0;
    for (int i = 0; i < n; i++) {
        stack[size++] = pushed[i];
        while (size > 0 && stack[size - 1] == popped[next]) {
            size--;
            next++;
        }
    }
    free(stack);
    return size == 0;
}
