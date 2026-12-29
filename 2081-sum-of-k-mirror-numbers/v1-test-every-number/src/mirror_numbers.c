#include "mirror_numbers.h"

#include <stdbool.h>

static bool is_mirror(long long number, int base) {
    long long reversed = 0;
    for (long long rest = number; rest > 0; rest /= base) reversed = base * reversed + rest % base;
    return reversed == number;
}

long long k_mirror(int k, int n) {
    long long sum = 0;
    for (long long number = 1; n > 0; number++) {
        if (!is_mirror(number, 10) || !is_mirror(number, k)) continue;
        sum += number;
        n--;
    }
    return sum;
}
