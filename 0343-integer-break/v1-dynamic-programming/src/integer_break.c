#include "integer_break.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int integer_break(int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    best[1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j < i; j++) best[i] = imax(best[i], j * imax(i - j, best[i - j]));
    }
    int result = best[n];
    free(best);
    return result;
}
