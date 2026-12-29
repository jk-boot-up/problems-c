#include "lexicographical_numbers.h"

/* Writes x and all numbers that start with its digits, and returns the place behind them. */
static int *visit(int x, int n, int *out) {
    if (x > n) return out;
    *out++ = x;
    for (int digit = 0; digit <= 9; digit++) out = visit(10 * x + digit, n, out);
    return out;
}

void lexical_order(int n, int *out) {
    for (int first = 1; first <= 9; first++) out = visit(first, n, out);
}
