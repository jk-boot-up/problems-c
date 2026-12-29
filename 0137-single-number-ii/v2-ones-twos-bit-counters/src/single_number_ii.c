#include "single_number_ii.h"

int single_number(const int *nums, int n) {
    int ones = 0, twos = 0; /* bits seen once / twice, modulo three */
    for (int i = 0; i < n; i++) {
        ones = (ones ^ nums[i]) & ~twos;
        twos = (twos ^ nums[i]) & ~ones;
    }
    return ones;
}
