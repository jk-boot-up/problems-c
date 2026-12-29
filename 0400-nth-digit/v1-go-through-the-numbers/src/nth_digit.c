#include "nth_digit.h"

#include <stdio.h>

int find_nth_digit(int n) {
    int number = 1, digits = 1;
    for (long long limit = 10; n > digits; number++) { /* limit: first number with more digits */
        n -= digits;
        if (number + 1 == limit) {
            limit *= 10;
            digits++;
        }
    }
    char text[12];
    snprintf(text, sizeof text, "%d", number);
    return text[n - 1] - '0';
}
