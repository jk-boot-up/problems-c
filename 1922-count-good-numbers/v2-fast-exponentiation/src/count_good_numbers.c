#include "count_good_numbers.h"

#define MOD 1000000007

int count_good_numbers(long long n) {
    long long result = n % 2 == 0 ? 1 : 5, base = 20;
    for (long long e = n / 2; e > 0; e /= 2) {
        if (e % 2 == 1) result = result * base % MOD;
        base = base * base % MOD;
    }
    return (int)result;
}
