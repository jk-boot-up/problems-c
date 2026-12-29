#include "number_of1_bits.h"

#include <stdint.h>

int hamming_weight(uint32_t n) {
    int count = 0;
    for (int i = 0; i < 32; i++) count += (n >> i) & 1;
    return count;
}
