#include "validate_stack_sequences.h"

#include <stdbool.h>

bool validate_stack_sequences(int *pushed, const int *popped, int n) {
    int size = 0, next = 0; /* the first `size` numbers of pushed are the stack */
    for (int i = 0; i < n; i++) {
        pushed[size++] = pushed[i];
        while (size > 0 && pushed[size - 1] == popped[next]) {
            size--;
            next++;
        }
    }
    return size == 0;
}
