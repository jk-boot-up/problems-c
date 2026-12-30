#include "two_keys_keyboard.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_steps(int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int i = 2; i <= n; i++) {
        best[i] = i;
        for (int d = 2; d < i; d++) {
            if (i % d == 0) best[i] = imin(best[i], best[d] + i / d);
        }
    }
    int result = best[n];
    free(best);
    return result;
}
