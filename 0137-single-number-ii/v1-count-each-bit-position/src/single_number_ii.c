#include "single_number_ii.h"

#include <stdint.h>

int single_number(const int *nums, int n) {
    uint32_t result = 0;
    for (int bit = 0; bit < 32; bit++) {
        int count = 0;
        for (int i = 0; i < n; i++) count += ((uint32_t)nums[i] >> bit) & 1;
        if (count % 3 != 0) result |= (uint32_t)1 << bit;
    }
    return (int)result;
}
