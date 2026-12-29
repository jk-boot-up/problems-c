#include "alternating_binary_string.h"

#include "util.h"

int min_operations(const char *s) {
    int zero = 0, one = 0; /* fewest changes if the last digit is 0 or 1 */
    for (; *s; s++) {
        int next_zero = one + (*s != '0'), next_one = zero + (*s != '1');
        zero = next_zero;
        one = next_one;
    }
    return imin(zero, one);
}
