#include "k_beauty.h"

#include <stdio.h>
#include <stdlib.h>

int divisor_substrings(int num, int k) {
    char digits[12], part[12];
    int length = snprintf(digits, sizeof digits, "%d", num), beauty = 0;
    for (int i = 0; i + k <= length; i++) {
        snprintf(part, sizeof part, "%.*s", k, digits + i);
        long long value = strtoll(part, NULL, 10);
        beauty += value != 0 && num % value == 0;
    }
    return beauty;
}
