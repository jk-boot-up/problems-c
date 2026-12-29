#include "product_minus_sum.h"

#include <stdio.h>

int subtract_product_and_sum(int n) {
    char digits[12];
    int product = 1, sum = 0;
    snprintf(digits, sizeof digits, "%d", n);
    for (const char *c = digits; *c; c++) {
        product *= *c - '0';
        sum += *c - '0';
    }
    return product - sum;
}
