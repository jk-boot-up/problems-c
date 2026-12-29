#include "reduce_integer_to_zero.h"

#include "util.h"

int min_operations(int n) {
    while (n % 2 == 0) n /= 2;
    if (n == 1) return 1;
    return 1 + imin(min_operations(n + 1), min_operations(n - 1));
}
