#include "minimize_xor.h"

int minimize_xor(int num1, int num2) {
    int x = num1, missing = __builtin_popcount(num2) - __builtin_popcount(num1);
    for (; missing > 0; missing--) x |= x + 1;
    for (; missing < 0; missing++) x &= x - 1;
    return x;
}
