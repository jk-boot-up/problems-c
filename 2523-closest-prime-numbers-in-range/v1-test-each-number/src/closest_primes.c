#include "closest_primes.h"

#include <stdbool.h>

#include "util.h"

static bool is_prime(int x) {
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

void closest_primes(int left, int right, int out[2]) {
    int last = -1;
    out[0] = out[1] = -1;
    for (int x = imax(2, left); x <= right; x++) {
        if (!is_prime(x)) continue;
        if (last > 0 && (out[0] < 0 || x - last < out[1] - out[0])) {
            out[0] = last;
            out[1] = x;
        }
        if (out[0] > 0 && out[1] - out[0] <= 2) return; /* no later pair is closer */
        last = x;
    }
}
