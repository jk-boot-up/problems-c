#include "number_of1_bits.h"

#include <stdint.h>

int hamming_weight(uint32_t n) {
    int count = 0;
    while (n != 0) {
        n &= n - 1; /* clears the lowest 1 */
        count++;
    }
    return count;
}
