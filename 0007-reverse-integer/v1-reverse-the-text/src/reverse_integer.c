#include "reverse_integer.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int reverse(int x) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%lld", llabs((long long)x));
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        char t = digits[l];
        digits[l] = digits[r];
        digits[r] = t;
    }
    long long value = strtoll(digits, NULL, 10);
    if (x < 0) value = -value;
    return value < INT_MIN || value > INT_MAX ? 0 : (int)value;
}
