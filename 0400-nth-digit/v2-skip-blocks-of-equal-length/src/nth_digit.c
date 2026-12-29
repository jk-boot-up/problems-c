#include "nth_digit.h"

#include <stdio.h>

int find_nth_digit(int n) {
    long long rest = n, first = 1; /* first: smallest number with so many digits */
    int digits = 1;
    while (rest > 9 * first * digits) {
        rest -= 9 * first * digits;
        first *= 10;
        digits++;
    }
    char text[24];
    snprintf(text, sizeof text, "%lld", first + (rest - 1) / digits);
    return text[(rest - 1) % digits] - '0';
}
