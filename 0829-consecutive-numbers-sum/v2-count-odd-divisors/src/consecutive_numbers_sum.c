#include "consecutive_numbers_sum.h"

int consecutive_numbers_sum(int n) {
    int ways = 1;
    while (n % 2 == 0) n /= 2;
    for (int p = 3; p * p <= n; p += 2) {
        int exponent = 0;
        for (; n % p == 0; n /= p) exponent++;
        ways *= exponent + 1;
    }
    return n > 1 ? ways * 2 : ways;
}
