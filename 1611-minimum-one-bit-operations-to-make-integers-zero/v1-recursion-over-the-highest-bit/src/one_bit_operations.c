#include "one_bit_operations.h"

int minimum_one_bit_operations(int n) {
    if (n == 0) return 0;
    int k = 31 - __builtin_clz((unsigned)n); /* the highest 1 bit */
    return (int)((2LL << k) - 1) - minimum_one_bit_operations(n ^ 1 << k);
}
