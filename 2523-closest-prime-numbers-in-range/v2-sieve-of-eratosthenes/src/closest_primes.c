#include "closest_primes.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void closest_primes(int left, int right, int out[2]) {
    bool *composite = xcalloc((size_t)right + 1, sizeof *composite);
    for (int p = 2; p * p <= right; p++) {
        if (composite[p]) continue;
        for (int m = p * p; m <= right; m += p) composite[m] = true;
    }
    int last = -1;
    out[0] = out[1] = -1;
    for (int x = imax(2, left); x <= right; x++) {
        if (composite[x]) continue;
        if (last > 0 && (out[0] < 0 || x - last < out[1] - out[0])) {
            out[0] = last;
            out[1] = x;
        }
        last = x;
    }
    free(composite);
}
