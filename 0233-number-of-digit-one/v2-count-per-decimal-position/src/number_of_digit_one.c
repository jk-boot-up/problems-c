#include "number_of_digit_one.h"

int count_digit_one(int n) {
    long long count = 0;
    for (long long p = 1; p <= n; p *= 10) { /* the ones at the place with this value */
        long long high = n / (10 * p), digit = n / p % 10, low = n % p;
        count += high * p;
        if (digit > 1) count += p;
        if (digit == 1) count += low + 1;
    }
    return (int)count;
}
