#include "sum_of_two_integers.h"

int get_sum(int a, int b) {
    unsigned sum = 0, carry = 0;
    for (unsigned mask = 1; mask != 0; mask <<= 1) {
        unsigned x = (unsigned)a & mask, y = (unsigned)b & mask;
        sum |= x ^ y ^ carry;
        carry = ((x & y) | (x & carry) | (y & carry)) << 1;
    }
    return (int)sum;
}
