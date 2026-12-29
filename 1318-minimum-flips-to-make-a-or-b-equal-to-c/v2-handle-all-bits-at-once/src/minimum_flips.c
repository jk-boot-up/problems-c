#include "minimum_flips.h"

static int count_ones(int x) {
    int ones = 0;
    for (; x != 0; x &= x - 1) ones++; /* removes the lowest 1 */
    return ones;
}

int min_flips(int a, int b, int c) {
    return count_ones((a | b) ^ c) + count_ones(a & b & ~c);
}
