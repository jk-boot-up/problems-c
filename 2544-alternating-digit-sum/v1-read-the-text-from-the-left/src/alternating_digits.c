#include "alternating_digits.h"

#include <stdio.h>

int alternate_digit_sum(int n) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    int sum = 0, sign = 1;
    for (const char *c = digits; *c; c++) {
        sum += sign * (*c - '0');
        sign = -sign;
    }
    return sum;
}
