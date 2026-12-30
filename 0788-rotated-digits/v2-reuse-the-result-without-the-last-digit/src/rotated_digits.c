#include "rotated_digits.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int rotated_digits(int n) {
    static const int DIGIT[] = {0, 0, 1, 2, 2, 1, 1, 2, 0, 1}; /* 0 stays the same, 1 changes, 2 is not valid */
    int *state = xcalloc((size_t)n + 1, sizeof *state), good = 0;
    for (int i = 1; i <= n; i++) {
        state[i] = imax(state[i / 10], DIGIT[i % 10]);
        good += state[i] == 1;
    }
    free(state);
    return good;
}
