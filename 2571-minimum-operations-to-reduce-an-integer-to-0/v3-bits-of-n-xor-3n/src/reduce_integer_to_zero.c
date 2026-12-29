#include "reduce_integer_to_zero.h"

int min_operations(int n) {
    return __builtin_popcount((unsigned)(n ^ 3 * n));
}
