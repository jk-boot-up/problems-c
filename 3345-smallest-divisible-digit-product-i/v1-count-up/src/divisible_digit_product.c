#include "divisible_digit_product.h"

static int product(int x) {
    int product = 1;
    for (; x > 0; x /= 10) product *= x % 10;
    return product;
}

int smallest_number(int n, int t) {
    while (product(n) % t != 0) n++;
    return n;
}
