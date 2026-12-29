#include "divide_two_integers.h"

#include <limits.h>
#include <stdbool.h>

int divide(int dividend, int divisor) {
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    bool negative = (dividend < 0) != (divisor < 0);
    int a = dividend > 0 ? -dividend : dividend, b = divisor > 0 ? -divisor : divisor;
    int quotient = 0; /* all four numbers are <= 0, because -2^31 fits into an int, but 2^31 does not */
    while (a <= b) {
        int chunk = b, multiple = -1;
        while (chunk >= INT_MIN / 2 && a <= chunk + chunk) {
            chunk += chunk;
            multiple += multiple;
        }
        a -= chunk;
        quotient += multiple;
    }
    return negative ? quotient : -quotient;
}
