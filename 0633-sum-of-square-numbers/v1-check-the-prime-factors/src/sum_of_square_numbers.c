#include "sum_of_square_numbers.h"

#include <stdbool.h>

bool judge_square_sum(int c) {
    for (int p = 2; (long long)p * p <= c; p++) {
        int exponent = 0;
        for (; c % p == 0; c /= p) exponent++;
        if (p % 4 == 3 && exponent % 2 == 1) return false;
    }
    return c % 4 != 3;
}
