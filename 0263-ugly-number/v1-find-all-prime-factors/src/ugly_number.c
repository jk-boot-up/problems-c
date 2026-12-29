#include "ugly_number.h"

#include <stdbool.h>

bool is_ugly(int n) {
    if (n <= 0) return false;
    for (int p = 2; (long long)p * p <= n; p++) {
        while (n % p == 0) {
            if (p > 5) return false;
            n /= p;
        }
    }
    return n <= 5;
}
