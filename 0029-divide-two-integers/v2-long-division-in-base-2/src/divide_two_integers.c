#include "divide_two_integers.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int divide(int dividend, int divisor) {
    long long rest = llabs((long long)dividend), d = llabs((long long)divisor), quotient = 0;
    for (int i = 31; i >= 0; i--) {
        if (d << i > rest) continue;
        rest -= d << i;
        quotient |= 1LL << i;
    }
    if ((dividend < 0) != (divisor < 0)) quotient = -quotient;
    return (int)lmin(quotient, INT_MAX);
}
