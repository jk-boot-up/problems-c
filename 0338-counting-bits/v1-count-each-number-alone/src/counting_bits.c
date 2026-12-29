#include "counting_bits.h"

#include "vec.h"

Vec count_bits(int n) {
    Vec count = {0};
    for (int i = 0; i <= n; i++) {
        int ones = 0;
        for (int x = i; x != 0; x &= x - 1) ones++; /* removes the lowest 1 */
        vec_push(&count, ones);
    }
    return count;
}
