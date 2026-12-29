#include "reordered_power_of_two.h"

#include <stdbool.h>

/* Returns the sum of 10^d over all digits d. */
static long long signature(long long x) {
    long long counts = 0;
    for (; x > 0; x /= 10) {
        long long place = 1;
        for (long long d = x % 10; d > 0; d--) place *= 10;
        counts += place;
    }
    return counts;
}

bool reordered_power_of_2(int n) {
    long long wanted = signature(n);
    for (int bit = 0; bit < 31; bit++) {
        if (signature(1LL << bit) == wanted) return true;
    }
    return false;
}
