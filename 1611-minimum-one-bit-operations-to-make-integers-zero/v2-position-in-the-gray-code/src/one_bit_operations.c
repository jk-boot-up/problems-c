#include "one_bit_operations.h"

int minimum_one_bit_operations(int n) {
    int index = 0;
    for (; n > 0; n >>= 1) index ^= n;
    return index;
}
