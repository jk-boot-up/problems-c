#include "count_primes.h"

#include <stdbool.h>

static bool is_prime(int x) {
    for (int d = 2; (long long)d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

int count_primes(int n) {
    int count = 0;
    for (int x = 2; x < n; x++) count += is_prime(x);
    return count;
}
