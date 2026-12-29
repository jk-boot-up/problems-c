#include "minimize_xor.h"

int minimize_xor(int num1, int num2) {
    int left = __builtin_popcount(num2), x = 0;
    for (int bit = 30; bit >= 0 && left > 0; bit--) {
        if ((num1 >> bit & 1) == 0) continue;
        x |= 1 << bit;
        left--;
    }
    for (int bit = 0; left > 0; bit++) {
        if ((x >> bit & 1) == 1) continue;
        x |= 1 << bit;
        left--;
    }
    return x;
}
